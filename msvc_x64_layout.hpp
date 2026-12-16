#ifndef VOLA_MSVC_X64_LAYOUT_HPP
#define VOLA_MSVC_X64_LAYOUT_HPP

#include <cstddef>
#include <cstdint>

namespace vola::msvc_x64 {

// Byte layouts recovered from raw_src. Address holds a DLL virtual address.
// The object declarations with unknown spans cover the observed fields, and
// may represent only a prefix of the allocated object.
using Address = std::uint64_t;

struct alignas(8) SmartPointer {
    Address object;         // +0x00
    Address control_block;  // +0x08
};

struct alignas(8) ControlBlock {
    Address vtable;             // +0x00
    std::uint32_t strong_refs;  // +0x08
    std::uint32_t weak_refs;    // +0x0c
};

// The third vector word is inferred from FUN_1800153e0 and the temporary
// vectors in FUN_18008eae0. Element stride depends on the vector's contents.
struct alignas(8) Vector {
    Address begin;           // +0x00
    Address end;             // +0x08
    Address allocation_end;  // +0x10
};

struct alignas(8) String {
    std::byte storage[0x10];  // +0x00, inline bytes or a heap address
    std::uint64_t size;       // +0x10
    std::uint64_t capacity;   // +0x18, inline up to 15 bytes
};

struct alignas(8) OrderedMap {
    Address head;        // +0x00, sentinel with root at sentinel +0x08
    std::uint64_t size;  // +0x08
};

// FUN_18008abe0 uses this header for both the numeric and handler maps.
struct alignas(8) TreeNode {
    Address left;                // +0x00
    Address parent;              // +0x08
    Address right;               // +0x10
    std::uint8_t color;           // +0x18
    std::uint8_t is_nil;          // +0x19
    std::byte unknown_1a[0x06];   // +0x1a
};

struct NumericOverrideEntry {
    TreeNode tree;                // +0x00
    std::int32_t symbol_id;        // +0x20
    std::byte unknown_24[0x04];    // +0x24
    SmartPointer value;           // +0x28, pointee's first word holds the value
};

struct HandlerEntry {
    TreeNode tree;         // +0x00
    String name;           // +0x20
    SmartPointer handler;  // +0x40
};

// FUN_1800904b0 reads the handler's first word as a vtable address.
struct alignas(8) HandlerVtable {
    Address unknown_00;  // +0x00
    Address evaluate;    // +0x08
};

// FUN_1800147c0, FUN_180097330, and FUN_180089cf0 use the same hash header.
struct UnorderedTable {
    float max_load_factor;       // +0x00
    std::byte unknown_04[0x04];  // +0x04
    Address list_head;           // +0x08
    std::uint64_t size;          // +0x10
    Vector bucket_bounds;        // +0x18, two node addresses per bucket
    std::uint64_t bucket_mask;   // +0x30
    std::uint64_t bucket_count;  // +0x38
};

struct RowEntry {
    Address next;           // +0x00
    Address previous;       // +0x08
    std::uint64_t row_key;  // +0x10
    Vector values;          // +0x18, double elements
};

// DAT_18011c0e0 is the hash header for entries used by FUN_180090880.
struct alignas(8) OperatorPrecedenceEntry {
    Address next;                // +0x00
    Address previous;            // +0x08
    std::int32_t operator_code;  // +0x10
    std::int32_t rank;           // +0x14
};

// FUN_180016370 and FUN_180016480 index both vectors before looking up a row.
struct TableValues {
    std::byte unknown_00[0x10];  // +0x00
    Vector row_keys;             // +0x10, 8-byte keys
    Vector column_ids;           // +0x28, 4-byte IDs (FUN_180015f80)
    UnorderedTable rows_by_key;  // +0x40, RowEntry nodes
};

// The token vector stores 0x10-byte SmartPointer records pointing here.
struct ExpressionToken {
    std::uint8_t kind;           // +0x00
    std::byte unknown_01[0x07];  // +0x01
    double number_or_opcode;     // +0x08
    SmartPointer reference;      // +0x10, weak EvaluationNode pointer
};

// FUN_1800946e0, FUN_1800904b0, and FUN_180094b10 access these fields.
struct EvaluationNode {
    std::uint8_t row_scope_flag;   // +0x00, tested by FUN_180094b10
    std::byte unknown_01[0x17];    // +0x01
    double number;                // +0x18
    std::uint8_t kind;             // +0x20
    std::byte unknown_21[0x07];    // +0x21
    Vector input_column_indices;  // +0x28, 4-byte indices
    Vector input_column_ids;      // +0x40, 4-byte IDs
    Vector tokens;                // +0x58, strong ExpressionToken pointers
    std::byte unknown_70[0x38];    // +0x70
    String text;                  // +0xa8
    std::int32_t symbol_id;        // +0xc8
    std::int32_t column_index;     // +0xcc
    std::byte unknown_d0[0x28];    // +0xd0
    String name;                  // +0xf8
    std::byte unknown_118[0x04];   // +0x118
    std::int32_t source_line;      // +0x11c
};

struct SymbolEnvironment {
    std::byte unknown_00[0x08];          // +0x000
    Address table;                      // +0x008, points to TableValues
    std::byte unknown_10[0xc0];          // +0x010
    Vector evaluation_nodes;            // +0x0d0
    OrderedMap local_handlers;          // +0x0e8, HandlerEntry nodes
    Vector column_nodes;                // +0x0f8
    std::byte unknown_110[0xc0];         // +0x110
    UnorderedTable referenced_globals;  // +0x1d0, FUN_180099e40
};

// FUN_1800904b0 and FUN_1800946e0 share this param_1 layout.
// FUN_180094b10 writes the current row. DAT_18011ce10 is a separate map.
struct EvaluationContext {
    SmartPointer owner;           // +0x00, weak pointer
    Address environment;          // +0x10, points to SymbolEnvironment
    std::byte unknown_18[0x28];    // +0x18
    OrderedMap numeric_overrides; // +0x40, NumericOverrideEntry nodes
    std::byte unknown_50[0x08];    // +0x50
    std::int32_t current_row;      // +0x58
};

static_assert(sizeof(float) == 4 && sizeof(double) == 8);
static_assert(sizeof(SmartPointer) == 0x10 && offsetof(SmartPointer, control_block) == 0x08);
static_assert(offsetof(ControlBlock, strong_refs) == 0x08 &&
              offsetof(ControlBlock, weak_refs) == 0x0c);
static_assert(sizeof(Vector) == 0x18 && offsetof(Vector, end) == 0x08 &&
              offsetof(Vector, allocation_end) == 0x10);
static_assert(sizeof(String) == 0x20 && offsetof(String, size) == 0x10 &&
              offsetof(String, capacity) == 0x18);
static_assert(sizeof(OrderedMap) == 0x10 && offsetof(OrderedMap, size) == 0x08);
static_assert(sizeof(TreeNode) == 0x20 && offsetof(TreeNode, parent) == 0x08 &&
              offsetof(TreeNode, right) == 0x10 && offsetof(TreeNode, color) == 0x18 &&
              offsetof(TreeNode, is_nil) == 0x19);
static_assert(sizeof(NumericOverrideEntry) == 0x38 &&
              offsetof(NumericOverrideEntry, symbol_id) == 0x20 &&
              offsetof(NumericOverrideEntry, value) == 0x28);
static_assert(sizeof(HandlerEntry) == 0x50 && offsetof(HandlerEntry, name) == 0x20 &&
              offsetof(HandlerEntry, handler) == 0x40);
static_assert(offsetof(HandlerVtable, evaluate) == 0x08);
static_assert(sizeof(UnorderedTable) == 0x40 && offsetof(UnorderedTable, list_head) == 0x08 &&
              offsetof(UnorderedTable, size) == 0x10 &&
              offsetof(UnorderedTable, bucket_bounds) == 0x18 &&
              offsetof(UnorderedTable, bucket_mask) == 0x30 &&
              offsetof(UnorderedTable, bucket_count) == 0x38);
static_assert(sizeof(RowEntry) == 0x30 && offsetof(RowEntry, previous) == 0x08 &&
              offsetof(RowEntry, row_key) == 0x10 && offsetof(RowEntry, values) == 0x18);
static_assert(sizeof(OperatorPrecedenceEntry) == 0x18 &&
              offsetof(OperatorPrecedenceEntry, previous) == 0x08 &&
              offsetof(OperatorPrecedenceEntry, operator_code) == 0x10 &&
              offsetof(OperatorPrecedenceEntry, rank) == 0x14);
static_assert(offsetof(TableValues, row_keys) == 0x10 &&
              offsetof(TableValues, column_ids) == 0x28 &&
              offsetof(TableValues, rows_by_key) == 0x40);
static_assert(sizeof(ExpressionToken) == 0x20 && offsetof(ExpressionToken, kind) == 0x00 &&
              offsetof(ExpressionToken, number_or_opcode) == 0x08 &&
              offsetof(ExpressionToken, reference) == 0x10);
static_assert(offsetof(EvaluationNode, row_scope_flag) == 0x00 &&
              offsetof(EvaluationNode, number) == 0x18 && offsetof(EvaluationNode, kind) == 0x20 &&
              offsetof(EvaluationNode, input_column_indices) == 0x28 &&
              offsetof(EvaluationNode, input_column_ids) == 0x40 &&
              offsetof(EvaluationNode, tokens) == 0x58 && offsetof(EvaluationNode, text) == 0xa8 &&
              offsetof(EvaluationNode, symbol_id) == 0xc8 &&
              offsetof(EvaluationNode, column_index) == 0xcc &&
              offsetof(EvaluationNode, name) == 0xf8 &&
              offsetof(EvaluationNode, source_line) == 0x11c);
static_assert(offsetof(SymbolEnvironment, table) == 0x08 &&
              offsetof(SymbolEnvironment, evaluation_nodes) == 0xd0 &&
              offsetof(SymbolEnvironment, local_handlers) == 0xe8 &&
              offsetof(SymbolEnvironment, column_nodes) == 0xf8 &&
              offsetof(SymbolEnvironment, referenced_globals) == 0x1d0);
static_assert(offsetof(EvaluationContext, owner) == 0x00 &&
              offsetof(EvaluationContext, environment) == 0x10 &&
              offsetof(EvaluationContext, numeric_overrides) == 0x40 &&
              offsetof(EvaluationContext, current_row) == 0x58);

}  // namespace vola::msvc_x64

#endif
