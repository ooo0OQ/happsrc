// Readable reconstruction of adc.cpp for the original 64-bit, little-endian layout.
// The FUN_ and DAT_ declarations below are dependencies from the original binary.
// A host linking this file must supply those symbols and the token control block vtable.

#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>

namespace adc {

using Word = unsigned long long;
using Status = std::uint32_t;

constexpr std::size_t inlineStringCapacity = 15;
constexpr std::size_t largeAllocationThreshold = 0x1000;
constexpr std::size_t allocationAlignment = 32;
constexpr std::size_t alignmentOverhead = sizeof(void*) + allocationAlignment - 1;
constexpr std::uint32_t missingId = 0xffffffff;
constexpr std::int32_t unmappedId = -1;

static_assert(sizeof(void*) == 8 && sizeof(Word) == 8 && sizeof(int) == 4);
static_assert(std::endian::native == std::endian::little);
static_assert(sizeof(double) == sizeof(Word) && std::numeric_limits<double>::is_iec559);

struct StringStorage {
    char storage[16]{};
    std::size_t length = 0;
    std::size_t capacity = inlineStringCapacity;

    char* data() {
        if (capacity <= inlineStringCapacity) {
            return storage;
        }
        char* allocation;
        std::memcpy(&allocation, storage, sizeof(allocation));
        return allocation;
    }
};

struct ControlBlock;

struct ControlBlockVtable {
    void (*destroyObject)(ControlBlock*);
    void (*deleteControlBlock)(ControlBlock*);
};

struct ControlBlock {
    const ControlBlockVtable* vtable;
    std::uint32_t strongCount;
    std::uint32_t weakCount;
};

// The binary's shared references occupy two adjacent machine words.
template <typename T>
struct ReferencePair {
    T* object = nullptr;
    ControlBlock* control = nullptr;
};

enum class TokenKind : std::uint8_t {
    Operator = 0,
    Number = 1,
    Reference = 2,
    End = 3,
};

struct Token {
    TokenKind kind = TokenKind::End;
    std::byte reserved[7]{};
    double number = 0.0;
    Word reservedTail[2]{};
};

using TokenReference = ReferencePair<Token>;

struct Expression {
    TokenReference* begin;
    TokenReference* end;
};

struct TokenAllocation {
    ControlBlock control;
    Token token;
};

enum class EntryKind : std::uint8_t {
    StoreResult = 1,
    Cached = 3,
};

struct EvaluationEntry {
    std::uint8_t startAtRowZero;
    std::byte reserved01[0x17];
    Word cachedResult;                        // +0x18
    EntryKind kind;                           // +0x20
    std::byte reserved21[7];
    std::int32_t* mappedIds;                   // +0x28
    std::byte reserved30[0x10];
    std::uint32_t* idsBegin;                   // +0x40
    std::uint32_t* idsEnd;
    std::byte reserved50[8];
    Expression expression;                    // +0x58
    std::byte reserved68[0x60];
    std::uint32_t lookupId;                    // +0xc8
    std::int32_t mappedId;                     // +0xcc
    std::byte reservedD0[0x4c];
    std::uint32_t diagnosticId;                // +0x11c
};

struct ReferencedEntry {
    std::byte reserved00[0x20];
    std::uint8_t checkName;
    std::byte reserved21[0x87];
    StringStorage name;                       // +0xa8
    std::byte reservedC8[0x54];
    std::uint32_t diagnosticId;                // +0x11c
};

using EntryReference = ReferencePair<EvaluationEntry>;
using ResolvedReference = ReferencePair<ReferencedEntry>;

struct ValueStore;

struct EvaluationData {
    std::byte reserved00[8];
    ValueStore* store;
    std::byte reserved10[0xc0];
    EntryReference* entriesBegin;             // +0xd0
    EntryReference* entriesEnd;
    std::byte reservedE0[0x18];
    EntryReference* remapBegin;                // +0xf8
    EntryReference* remapEnd;
};

struct EvaluationContext {
    std::byte reserved00[0x10];
    EvaluationData* data;
    std::byte reserved18[0x40];
    std::int32_t firstRow;                     // +0x58
};

struct OptionState {
    std::byte reserved00[0x210];
    std::uint8_t option;
};

struct RequestContext {
    std::byte reserved00[0x30];
    OptionState* options;
    std::byte reserved38[8];
    EvaluationContext* evaluation;
};

static_assert(offsetof(StringStorage, length) == 0x10);
static_assert(offsetof(StringStorage, capacity) == 0x18 && sizeof(StringStorage) == 0x20);
static_assert(offsetof(ControlBlock, strongCount) == 8 && offsetof(ControlBlock, weakCount) == 12);
static_assert(sizeof(TokenReference) == 0x10 && sizeof(EntryReference) == 0x10);
static_assert(sizeof(ResolvedReference) == 0x10);
static_assert(offsetof(Token, number) == 8);
static_assert(offsetof(TokenAllocation, token) == 0x10 && sizeof(TokenAllocation) == 0x30);
static_assert(offsetof(EvaluationEntry, cachedResult) == 0x18);
static_assert(offsetof(EvaluationEntry, kind) == 0x20);
static_assert(offsetof(EvaluationEntry, mappedIds) == 0x28);
static_assert(offsetof(EvaluationEntry, idsBegin) == 0x40 && offsetof(EvaluationEntry, idsEnd) == 0x48);
static_assert(offsetof(EvaluationEntry, expression) == 0x58);
static_assert(offsetof(EvaluationEntry, lookupId) == 0xc8 && offsetof(EvaluationEntry, mappedId) == 0xcc);
static_assert(offsetof(EvaluationEntry, diagnosticId) == 0x11c);
static_assert(offsetof(ReferencedEntry, checkName) == 0x20);
static_assert(offsetof(ReferencedEntry, name) == 0xa8 && offsetof(ReferencedEntry, diagnosticId) == 0x11c);
static_assert(offsetof(EvaluationData, store) == 8);
static_assert(offsetof(EvaluationData, entriesBegin) == 0xd0 && offsetof(EvaluationData, entriesEnd) == 0xd8);
static_assert(offsetof(EvaluationData, remapBegin) == 0xf8 && offsetof(EvaluationData, remapEnd) == 0x100);
static_assert(offsetof(EvaluationContext, data) == 0x10 && offsetof(EvaluationContext, firstRow) == 0x58);
static_assert(offsetof(OptionState, option) == 0x210);
static_assert(offsetof(RequestContext, options) == 0x30 && offsetof(RequestContext, evaluation) == 0x40);

extern StringStorage DAT_180114728;
extern StringStorage s_ExtraMsg_180114748;
extern StringStorage DAT_180114768;
extern StringStorage s_DRAWNULL_180112168;
extern const char DAT_1800e8b80[];
extern const char DAT_180114608[];
extern const ControlBlockVtable tokenControlBlockVtable; // std::_Ref_count_obj2<>::vftable

extern void FUN_1800414d0(StringStorage* source, StringStorage* derived);
extern void FUN_180049990(StringStorage*, StringStorage* key, Status* value, char separator);
extern void FUN_180049e10(StringStorage*, StringStorage* key, StringStorage* value, char separator);
extern void FUN_18001c7c0(StringStorage*, std::size_t count, char fill,
                          const char* source, std::size_t sourceLength);

extern Word FUN_180015f80(ValueStore*, std::uint32_t id);
extern Word FUN_180016460(ValueStore*);
extern void FUN_180016480(ValueStore*, long long row, long long id, Word result);
extern void FUN_180017590(EntryReference*);
extern char FUN_180099600(EvaluationData*);
extern void FUN_180099e60(EvaluationData*);
extern void FUN_18009a000(EvaluationData*, int);
extern void FUN_18003f990(StringStorage*, const char* format, std::uint32_t id);

extern ResolvedReference* FUN_180094a50(Token*, ResolvedReference* output);
extern Status FUN_1800946e0(EvaluationContext*, ResolvedReference*, int row,
                           char singlePass, StringStorage*, void* result);
extern bool FUN_180090880(EvaluationContext*, int incomingOperator, std::uint32_t pendingOperator);
extern bool FUN_18001eaf0(double, double);
extern void FUN_18008a850(TokenReference* destination, TokenReference* source);
extern void* FUN_1800c775c(std::size_t size);
[[noreturn]] extern void FUN_180015b70();
[[noreturn]] extern void FUN_1800158e0();

} // namespace adc

extern "C" [[noreturn]] void _invalid_parameter_noinfo_noreturn();

namespace adc {
namespace {

void freeAllocation(void* data, std::size_t size) {
    if (size >= largeAllocationThreshold) {
        const auto address = reinterpret_cast<std::uintptr_t>(data);
        void* base;
        std::memcpy(&base, reinterpret_cast<const void*>(address - sizeof(base)), sizeof(base));
        if (address - sizeof(base) - reinterpret_cast<std::uintptr_t>(base)
            >= allocationAlignment) {
            _invalid_parameter_noinfo_noreturn();
        }
        data = base;
    }
    std::free(data);
}

struct TemporaryString {
    StringStorage value;

    ~TemporaryString() {
        if (value.capacity > inlineStringCapacity) {
            freeAllocation(value.data(), value.capacity + 1);
        }
    }
};

void retain(ControlBlock* control) {
    if (control != nullptr) {
        std::atomic_ref(control->strongCount).fetch_add(1);
    }
}

void release(ControlBlock* control) {
    if (control != nullptr && std::atomic_ref(control->strongCount).fetch_sub(1) == 1) {
        control->vtable->destroyObject(control);
        if (std::atomic_ref(control->weakCount).fetch_sub(1) == 1) {
            control->vtable->deleteControlBlock(control);
        }
    }
}

template <typename T>
void assignReference(ReferencePair<T>& destination, const ReferencePair<T>& source) {
    retain(source.control);
    auto* oldControl = destination.control;
    destination = source;
    release(oldControl);
}

template <typename T>
struct LocalReference {
    ReferencePair<T> value;

    ~LocalReference() {
        release(value.control);
    }

    LocalReference() = default;
    LocalReference(const LocalReference&) = delete;
    LocalReference& operator=(const LocalReference&) = delete;
};

// A logical pop leaves the shared reference in its slot until overwrite or cleanup.
class TokenSlots {
public:
    explicit TokenSlots(std::size_t count) : count_(count) {
        if (count_ > std::numeric_limits<std::size_t>::max() / sizeof(TokenReference)) {
            FUN_180015b70();
        }

        const std::size_t size = count_ * sizeof(TokenReference);
        if (size >= largeAllocationThreshold) {
            if (size > std::numeric_limits<std::size_t>::max() - alignmentOverhead) {
                FUN_1800158e0();
            }
            void* base = FUN_1800c775c(size + alignmentOverhead);
            if (base == nullptr) {
                _invalid_parameter_noinfo_noreturn();
            }
            const auto address = reinterpret_cast<std::uintptr_t>(base);
            const auto aligned = (address + alignmentOverhead) & ~(allocationAlignment - 1);
            std::memcpy(reinterpret_cast<void*>(aligned - sizeof(base)), &base, sizeof(base));
            slots_ = reinterpret_cast<void*>(aligned);
        } else if (size != 0) {
            slots_ = FUN_1800c775c(size);
            if (slots_ == nullptr) {
                std::abort();
            }
        }
        if (slots_ != nullptr) {
            entries_ = ::new (slots_) TokenReference[count_]{};
        }
    }

    ~TokenSlots() {
        clearReferences();
        if (slots_ != nullptr) {
            freeAllocation(slots_, count_ * sizeof(TokenReference));
        }
    }

    TokenSlots(const TokenSlots&) = delete;
    TokenSlots& operator=(const TokenSlots&) = delete;

    TokenReference& operator[](std::size_t index) { return entries_[index]; }

    void clearReferences() {
        if (entries_ != nullptr) {
            for (std::size_t i = 0; i < count_; ++i) {
                release(entries_[i].control);
            }
            entries_ = nullptr;
        }
    }

private:
    std::size_t count_;
    void* slots_ = nullptr;
    TokenReference* entries_ = nullptr;
};

TokenReference allocateToken(TokenKind kind, double number) {
    void* storage = FUN_1800c775c(sizeof(TokenAllocation));
    if (storage == nullptr) {
        // The corresponding decompiler branches write through the token at address 0x10.
        std::abort();
    }
    auto* allocation = ::new (storage) TokenAllocation{{&tokenControlBlockVtable, 1, 1}, {}};
    allocation->token.kind = kind;
    allocation->token.number = number;
    return {&allocation->token, &allocation->control};
}

enum class Opcode : int {
    Or = 15,
    And = 20,
    Equal = 25,
    NotEqual = 30,
    LessOrEqual = 35,
    Less = 40,
    GreaterOrEqual = 45,
    Greater = 50,
    Subtract = 60,
    Add = 65,
    Remainder = 70,
    Multiply = 75,
    Divide = 80,
    Ignored = 89,
    Minus = 90,
    CloseGroup = 95,
    OpenGroup = 100,
    StackSentinel = 200,
};

enum class TokenAction {
    Finish,
    PushOperator,
    PopOperator,
    Reduce,
    NegateNext,
    PushZeroAndMinus,
    Repeat,
};

TokenAction actionForOperator(EvaluationContext* context, const Token& incoming,
                              const Token& pending, TokenReference* next) {
    const auto opcode = static_cast<Opcode>(static_cast<int>(incoming.number));
    const auto pendingCode = static_cast<std::uint32_t>(pending.number);

    switch (opcode) {
        case Opcode::Or:
        case Opcode::And:
        case Opcode::Equal:
        case Opcode::NotEqual:
        case Opcode::LessOrEqual:
        case Opcode::Less:
        case Opcode::GreaterOrEqual:
        case Opcode::Greater:
        case Opcode::Subtract:
        case Opcode::Add:
        case Opcode::Remainder:
        case Opcode::Multiply:
        case Opcode::Divide:
            if (pending.kind == TokenKind::End ||
                (pending.kind == TokenKind::Operator &&
                 (FUN_180090880(context, static_cast<int>(opcode), pendingCode) ||
                  pendingCode == static_cast<std::uint32_t>(Opcode::OpenGroup)))) {
                return TokenAction::PushOperator;
            }
            return TokenAction::Reduce;
        case Opcode::Minus:
            return next->object->kind == TokenKind::Operator
                ? TokenAction::PushZeroAndMinus : TokenAction::NegateNext;
        case Opcode::CloseGroup:
            return pending.kind == TokenKind::Operator &&
                   pendingCode == static_cast<std::uint32_t>(Opcode::OpenGroup)
                ? TokenAction::PopOperator : TokenAction::Reduce;
        case Opcode::OpenGroup:
            return TokenAction::PushOperator;
        default:
            return TokenAction::Repeat;
    }
}

double applyBinaryOperator(Opcode opcode, double left, double right) {
    switch (opcode) {
        case Opcode::Or:             return left != 0.0 || right != 0.0;
        case Opcode::And:            return left != 0.0 && right != 0.0;
        case Opcode::Equal:          return FUN_18001eaf0(left, right);
        case Opcode::NotEqual:       return !FUN_18001eaf0(left, right);
        case Opcode::LessOrEqual:    return left <= right;
        case Opcode::Less:           return !FUN_18001eaf0(left, right) && left < right;
        case Opcode::GreaterOrEqual: return right <= left;
        case Opcode::Greater:        return !FUN_18001eaf0(left, right) && right < left;
        case Opcode::Subtract:
        case Opcode::Minus:          return left - right;
        case Opcode::Add:            return right + left;
        case Opcode::Remainder:
            if (FUN_18001eaf0(right, 0.0)) {
                return 0.0;
            }
            return static_cast<int>(left) % static_cast<int>(right);
        case Opcode::Multiply:       return right * left;
        case Opcode::Divide:         return FUN_18001eaf0(right, 0.0) ? 0.0 : left / right;
        default:                     return 0.0;
    }
}

Status evaluateReference(EvaluationContext* context, Token* token, int row,
                         char singlePass, StringStorage* details, void* result) {
    // The call site in adc.cpp leaves cleanup of this two-word temporary to the evaluator.
    ResolvedReference resolved;
    return FUN_1800946e0(context, FUN_180094a50(token, &resolved), row, singlePass, details, result);
}

Status readOperand(EvaluationContext* context, Token* token, int row,
                   char singlePass, StringStorage* details, double& number) {
    if (token->kind == TokenKind::Reference) {
        return evaluateReference(context, token, row, singlePass, details, &number);
    }
    number = token->number;
    return 0;
}

bool hasNameOtherThanDrawNull(Token* token) {
    // Keep all three temporaries live through the comparison, as in the original.
    LocalReference<ReferencedEntry> existence;
    if (FUN_180094a50(token, &existence.value)->object == nullptr) {
        return false;
    }
    LocalReference<ReferencedEntry> kind;
    if (FUN_180094a50(token, &kind.value)->object->checkName != 1) {
        return false;
    }
    LocalReference<ReferencedEntry> named;
    auto& name = FUN_180094a50(token, &named.value)->object->name;
    auto& drawNull = s_DRAWNULL_180112168;
    return name.length != drawNull.length ||
           std::memcmp(name.data(), drawNull.data(), name.length) != 0;
}

Status evaluateExpression(EvaluationContext* context, const Expression& expression, int row,
                          char singlePass, Word* result, StringStorage* details,
                          std::uint32_t diagnosticId) {
    if (expression.begin == expression.end) {
        return 0;
    }
    const auto span = expression.end - expression.begin; // Check when become non-0
    if (span == 2 && expression.begin->object->kind == TokenKind::Reference) {
        // The decompiler recovered only the low 32 bits of this fast-path status.
        return evaluateReference(context, expression.begin->object, row, singlePass, details, result);
    }

    const int tokenCount = static_cast<int>(span);
    TokenSlots operators(static_cast<std::size_t>(tokenCount));
    LocalReference<Token> sentinel;
    sentinel.value = allocateToken(TokenKind::End, static_cast<int>(Opcode::StackSentinel));
    if (tokenCount == 0) {
        std::abort();
    }
    assignReference(operators[0], sentinel.value);

    TokenSlots operands(static_cast<std::size_t>(tokenCount));
    LocalReference<Token> lastLeftOperand;
    std::size_t operatorDepth = 1;
    std::size_t operandDepth = 0;
    int index = 0;

    while (index < tokenCount) {
        auto* current = expression.begin + index; // type: ReferencePair<Token>
        Token* token = current->object;

        if (token->kind != TokenKind::Operator && token->kind != TokenKind::End) { // xOperator xEnd : Reference/Number
            FUN_18008a850(&operands[operandDepth++], current); // probably store
            ++index;
            continue;
        }
        if (token->kind == TokenKind::Operator && token->number == static_cast<int>(Opcode::Ignored)) {
            ++index;
            continue;
        }

        const Token& pending = *operators[operatorDepth - 1].object;
        const auto action = token->kind == TokenKind::End
            ? (pending.kind == TokenKind::End ? TokenAction::Finish : TokenAction::Reduce)
            : actionForOperator(context, *token, pending, current + 1);

        if (action == TokenAction::Finish) {
            break;
        }

        switch (action) {
            case TokenAction::PushOperator:
                FUN_18008a850(&operators[operatorDepth++], current);
                ++index;
                break;
            case TokenAction::PopOperator:
                --operatorDepth;
                ++index;
                break;
            case TokenAction::Reduce: {
                if (operandDepth == 0) {
                    *result = 0;
                    return 0;
                }
                const auto opcode = static_cast<Opcode>(static_cast<int>(pending.number));
                --operatorDepth;
                double right = 0.0;
                if (const auto status = readOperand(context, operands[operandDepth - 1].object,
                                                    row, singlePass, details, right)) {
                    return status;
                }
                if (operandDepth < 2) {
                    FUN_18003f990(details, DAT_180114608, diagnosticId);
                    return 4;
                }

                auto& leftSlot = operands[operandDepth - 2];
                assignReference(lastLeftOperand.value, leftSlot);
                double left = 0.0;
                if (const auto status = readOperand(context, lastLeftOperand.value.object,
                                                    row, singlePass, details, left)) {
                    return status;
                }

                LocalReference<Token> calculated;
                calculated.value = allocateToken(TokenKind::Number, applyBinaryOperator(opcode, left, right));
                assignReference(leftSlot, calculated.value);
                --operandDepth;
                // Reconsider the current input with the new top operator.
                break;
            }
            case TokenAction::NegateNext: {
                LocalReference<Token> negated;
                negated.value = allocateToken(TokenKind::Number, 0.0);
                auto* next = expression.begin[index + 1].object;
                Word bits;
                if (next->kind == TokenKind::Number) {
                    bits = std::bit_cast<Word>(next->number);
                } else {
                    if (const auto status = evaluateReference(context, next, row, singlePass, details, result)) {
                        return status;
                    }
                    bits = *result;
                }
                constexpr Word signBit = Word{1} << 63;
                negated.value.object->number = std::bit_cast<double>(bits ^ signBit);
                assignReference(operands[operandDepth++], negated.value);
                index += 2;
                break;
            }
            case TokenAction::PushZeroAndMinus: {
                LocalReference<Token> zero;
                zero.value = allocateToken(TokenKind::Number, 0.0);
                assignReference(operands[operandDepth++], zero.value);
                FUN_18008a850(&operators[operatorDepth++], current);
                ++index;
                break;
            }
            case TokenAction::Repeat:
                // The original leaves the cursor unchanged for an unrecognized opcode.
            case TokenAction::Finish:
                break;
        }
    }

    operators.clearReferences();
    if (operandDepth == 0) {
        operands.clearReferences();
        *result = 0;
        return 0;
    }

    auto* finalToken = operands[operandDepth - 1].object;
    if (operandDepth == 1 && finalToken->kind == TokenKind::Reference &&
        hasNameOtherThanDrawNull(finalToken)) {
        LocalReference<ReferencedEntry> named;
        auto* entry = FUN_180094a50(finalToken, &named.value)->object;
        FUN_18003f990(details, DAT_180114608, entry->diagnosticId);
        return 0x7d1;
    }
    if (finalToken->kind == TokenKind::Reference) {
        if (const auto status = evaluateReference(context, finalToken, row, singlePass, details, result)) {
            return status;
        }
    } else {
        *result = std::bit_cast<Word>(finalToken->number);
    }
    operands.clearReferences();
    return 0;
}

void refreshMappedIds(EvaluationContext* context) {// Use FUN_180015f80, compute mappedId(s) for EvaluationEntry of context->data
    auto* const end = context->data->remapEnd; // type: ReferencePair<EvaluationEntry>*
    for (auto* slot = context->data->remapBegin; slot != end; ++slot) {
        auto* entry = slot->object; // EvaluationEntry*+
        if (entry->lookupId != missingId) {
            entry->mappedId = static_cast<std::int32_t>(FUN_180015f80(context->data->store, entry->lookupId));
        }

        entry = slot->object;
        for (std::size_t i = 0; i < static_cast<std::size_t>(entry->idsEnd - entry->idsBegin); ++i) {
            const auto mapped = FUN_180015f80(context->data->store, entry->idsBegin[i]);
            entry->mappedIds[i] = static_cast<std::int32_t>(mapped);
        }
    }
}

Status evaluateEntry(EvaluationContext* context, const EntryReference& source, int row,
                     char singlePass, StringStorage* details) { // use FUN_180016480, and FUN_180017590, add row one by one, parse
    retain(source.control);
    auto entry = source;
    if (entry.object->kind == EntryKind::Cached) {
        if (singlePass == 0 && entry.object->mappedId != unmappedId) {
            FUN_180016480(context->data->store, row, entry.object->mappedId, entry.object->cachedResult);
        }
        release(entry.control);
        return 0;
    }

    Word result = 0;
    const auto status = evaluateExpression(context, entry.object->expression, row, singlePass,
                                           &result, details, entry.object->diagnosticId);
    if (status == 0 && singlePass == 0 && entry.object->kind == EntryKind::StoreResult &&
        entry.object->mappedId != unmappedId) {
        FUN_180016480(context->data->store, row, entry.object->mappedId, result);
    }
    FUN_180017590(&entry);
    return status;
}

Status evaluateEntries(EvaluationContext* context, int firstRow, char singlePass, StringStorage* details) {
    // context->data contains 16 or 8 ReferencePair<EvaluationEntry>
    /* structure of 16: (cache for first 24 bytes EvaluationEntry, 24-31 bytes seems to be 0)
    [0] Entry=0x1aff75ffcf0 lookupId=20000 mappedId=1 tokenBegin=0x1afe84421b0 tokenEnd=0x1afe84421d0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe84421b0 expressionEnd=0x1afe84421d0
    [1] Entry=0x1aff75fd980 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8441e80 tokenEnd=0x1afe8441ea0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441e80 expressionEnd=0x1afe8441ea0
    [2] Entry=0x1aff75fe2b0 lookupId=20001 mappedId=3 tokenBegin=0x1afe8441880 tokenEnd=0x1afe84418a0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441880 expressionEnd=0x1afe84418a0
    [3] Entry=0x1aff75fdad0 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8441be0 tokenEnd=0x1afe8441c00 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441be0 expressionEnd=0x1afe8441c00
    [4] Entry=0x1aff76000e0 lookupId=20002 mappedId=4 tokenBegin=0x1afe84422a0 tokenEnd=0x1afe84422c0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe84422a0 expressionEnd=0x1afe84422c0
    [5] Entry=0x1aff75febe0 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8441cd0 tokenEnd=0x1afe8441cf0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441cd0 expressionEnd=0x1afe8441cf0
    [6] Entry=0x1aff75fe7f0 lookupId=20003 mappedId=5 tokenBegin=0x1afe8441eb0 tokenEnd=0x1afe8441ed0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441eb0 expressionEnd=0x1afe8441ed0
    [7] Entry=0x1aff75fd6e0 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8441d30 tokenEnd=0x1afe8441d50 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441d30 expressionEnd=0x1afe8441d50
    [8] Entry=0x1aff75fea90 lookupId=20004 mappedId=6 tokenBegin=0x1afe8441af0 tokenEnd=0x1afe8441b10 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441af0 expressionEnd=0x1afe8441b10
    [9] Entry=0x1aff75fc480 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe84419d0 tokenEnd=0x1afe84419f0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe84419d0 expressionEnd=0x1afe84419f0
    [10] Entry=0x1aff74f0530 lookupId=20005 mappedId=7 tokenBegin=0x1afe8441ca0 tokenEnd=0x1afe8441cc0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441ca0 expressionEnd=0x1afe8441cc0
    [11] Entry=0x1aff74f20c0 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe84422d0 tokenEnd=0x1afe84422f0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe84422d0 expressionEnd=0x1afe84422f0
    [12] Entry=0x1aff74f1250 lookupId=20006 mappedId=8 tokenBegin=0x1afe8442210 tokenEnd=0x1afe8442230 cache1=1855027610112 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8442210 expressionEnd=0x1afe8442230
    [13] Entry=0x1aff74f07d0 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8441ac0 tokenEnd=0x1afe8441ae0 cache1=1855027611136 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8441ac0 expressionEnd=0x1afe8441ae0
    [14] Entry=0x1aff75cc6a0 lookupId=20007 mappedId=9 tokenBegin=0x1afe8442c30 tokenEnd=0x1afe8442c50 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8442c30 expressionEnd=0x1afe8442c50
    [15] Entry=0x1afe061db50 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8442480 tokenEnd=0x1afe84424a0 cache1=0 cache2=1854894933856 cache3=1854894933840 expressionBegin=0x1afe8442480 expressionEnd=0x1afe84424a0
    */
    /* structure of 8:
    [0] Entry=0x1aff75dc140 lookupId=20000 mappedId=1 tokenBegin=0x1afe83b6420 tokenEnd=0x1afe83b6460 cache1=0 cache2=1854841766432 cache3=1854841766416 expressionBegin=0x1afe83b6420 expressionEnd=0x1afe83b6460
    [1] Entry=0x1aff75dcd10 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8442630 tokenEnd=0x1afe8442650 cache1=8388349482766577000 cache2=1854841766432 cache3=1854841766416 expressionBegin=0x1afe8442630 expressionEnd=0x1afe8442650
    [2] Entry=0x1aff75dc290 lookupId=20001 mappedId=5 tokenBegin=0x1afe8442690 tokenEnd=0x1afe84426b0 cache1=0 cache2=1854841766432 cache3=1854841766416 expressionBegin=0x1afe8442690 expressionEnd=0x1afe84426b0
    [3] Entry=0x1aff75dbab0 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe84424b0 tokenEnd=0x1afe84424d0 cache1=0 cache2=1854841766432 cache3=1854841766416 expressionBegin=0x1afe84424b0 expressionEnd=0x1afe84424d0
    [4] Entry=0x1aff75db2d0 lookupId=20002 mappedId=6 tokenBegin=0x1afe8442510 tokenEnd=0x1afe8442530 cache1=0 cache2=1854841766432 cache3=1854841766416 expressionBegin=0x1afe8442510 expressionEnd=0x1afe8442530
    [5] Entry=0x1aff75dde20 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8442d80 tokenEnd=0x1afe8442da0 cache1=8233462116946164000 cache2=1854841766432 cache3=1854841766416 expressionBegin=0x1afe8442d80 expressionEnd=0x1afe8442da0
    [6] Entry=0x1aff75ddf70 lookupId=20003 mappedId=7 tokenBegin=0x1afe84427e0 tokenEnd=0x1afe8442800 cache1=0 cache2=1854841766432 cache3=1854841766416 expressionBegin=0x1afe84427e0 expressionEnd=0x1afe8442800
    [7] Entry=0x1aff75de0c0 lookupId=4294967295 mappedId=-1 tokenBegin=0x1afe8442390 tokenEnd=0x1afe84423b0 cache1=0 cache2=1854841766432 cache3=1854841766416 expressionBegin=0x1afe8442390 expressionEnd=0x1afe84423b0
    */
    context->firstRow = firstRow;
    auto* data = context->data;
    if (data == nullptr || data->entriesBegin == data->entriesEnd) {
        return 0;
    }

    refreshMappedIds(context);
    data = context->data;
    if (singlePass != 0) {
        auto* const end = data->entriesEnd;
        for (auto* slot = data->entriesBegin; slot != end; ++slot) { //slot ReferencePair<EvaluationEntry>*
            if (const auto status = evaluateEntry(context, *slot, 0, 1, details)) {
                return status;
            }
        }
        return 0;
    }

    if (FUN_180099600(data) != 0) {
        FUN_180099e60(context->data);
        FUN_18009a000(context->data, 0);
    }
    data = context->data;
    const Word rowCount = FUN_180016460(data->store);
    const Word start = static_cast<Word>(firstRow);
    auto* const begin = data->entriesBegin;
    auto* const end = data->entriesEnd;

    for (auto* probe = begin; probe != end; ++probe) {
        if (probe->object->startAtRowZero != 0) {
            // One entry needs earlier rows. Visit all rows for each entry in order.
            for (auto* slot = begin; slot != end; ++slot) {
                const Word entryStart = slot->object->startAtRowZero != 0 ? 0 : start;
                for (Word row = entryStart; row < rowCount; ++row) {
                    if (const auto status = evaluateEntry(context, *slot, static_cast<int>(row), 0, details)) {
                        return status;
                    }
                }
            }
            return 0;
        }
    }

    for (Word row = start; row < rowCount; ++row) {
        auto* const rowEnd = data->entriesEnd;
        for (auto* slot = data->entriesBegin; slot != rowEnd; ++slot) {
            if (const auto status = evaluateEntry(context, *slot, static_cast<int>(row), 0, details)) {
                return status;
            }
        }
    }
    return 0;
}

} // namespace
} // namespace adc

// Keep the four entry point names and machine-word signatures from the excerpt.
void FUN_180099fe0(long long stateAddress, std::uint8_t option) {
    reinterpret_cast<adc::OptionState*>(stateAddress)->option = option;
}

adc::Word FUN_18008eae0(adc::Word* context, long long* expression, int row, char singlePass,
                        adc::Word* result, long long* details, std::uint32_t diagnosticId) {
    return adc::evaluateExpression(reinterpret_cast<adc::EvaluationContext*>(context),
                                   *reinterpret_cast<const adc::Expression*>(expression),
                                   row, singlePass, result,
                                   reinterpret_cast<adc::StringStorage*>(details), diagnosticId);
}

adc::Word FUN_180094b10(long long contextAddress, int firstRow, char singlePass, long long* details) {
    return adc::evaluateEntries(reinterpret_cast<adc::EvaluationContext*>(contextAddress),
                                firstRow, singlePass, reinterpret_cast<adc::StringStorage*>(details));
}

long long* FUN_1800adc10(long long contextAddress, long long* output, int firstRow, std::uint8_t option) {
    using namespace adc;
    auto* context = reinterpret_cast<RequestContext*>(contextAddress);
    TemporaryString details;
    TemporaryString derivedDetails;

    FUN_180099fe0(reinterpret_cast<long long>(context->options), option);
    auto status = evaluateEntries(context->evaluation, firstRow, 0, &details.value);
    FUN_1800414d0(&details.value, &derivedDetails.value);

    auto* message = ::new (output) StringStorage{};
    message->storage[0] = '{';
    message->length = 1;
    FUN_180049990(message, &DAT_180114728, &status, 1);
    FUN_180049e10(message, &s_ExtraMsg_180114748, &details.value, 1);
    FUN_180049e10(message, &DAT_180114768, &derivedDetails.value, 0);

    if (message->length == message->capacity) {
        FUN_18001c7c0(message, 1, 0, DAT_1800e8b80, 1);
    } else {
        const auto previousLength = message->length++;
        char* data = message->data();
        data[previousLength] = '}';
        data[previousLength + 1] = '\0';
    }
    return output;
}
