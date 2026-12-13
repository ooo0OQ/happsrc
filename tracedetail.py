import frida
import json
import threading

PID = 23504

JS = r"""
const moduleName = "lib_hevo_parser.dll";
const mod = Process.getModuleByName(moduleName);

// Ghidra address 0x18009af70 - image base 0x180000000
const target = mod.base.add(0x9af70);

console.log("[+] Module base:", mod.base);
console.log("[+] Hook address:", target);

Interceptor.attach(target, {
    onEnter(args) {
        this.callId = Math.random().toString(16).slice(2);
        this.entryT = Date.now();
        console.log("Enter:", this.callId);
        console.log("Enter Time:", this.entryT);
        try {
            // RCX = RequestContext*
            const requestContext = args[0];
            this.req = args[0];
            if (requestContext.isNull()) {
                console.log("[-] Null RequestContext");
                return;
            }

            // RequestContext + 0x40 = EvaluationContext*
            const evaluationContext =
                requestContext.add(0x40).readPointer();

            if (evaluationContext.isNull()) {
                console.log("[-] Null EvaluationContext");
                return;
            }

            // EvaluationContext + 0x10 = EvaluationData*
            const data =
                evaluationContext.add(0x10).readPointer();

            if (data.isNull()) {
                console.log("[-] Null EvaluationData");
                return;
            }

            // EvaluationData + 0xd0 / + 0xd8
            const entriesBegin =
                data.add(0xd0).readPointer();

            const entriesEnd =
                data.add(0xd8).readPointer();

            
            const rmbegin = data.add(0xf8).readPointer();
            const rmend = data.add(0x100).readPointer();

            console.log("\n------ exec_parser_cal ------");
            console.log("RequestContext:     ", requestContext);
            console.log("EvaluationContext:  ", evaluationContext);
            console.log("EvaluationData:     ", data);
            console.log("entriesBegin:       ", entriesBegin);
            console.log("entriesEnd:         ", entriesEnd);
            console.log("rmb:", rmbegin);
            console.log("rme:",rmend);

            if (!entriesBegin.isNull() &&
                !entriesEnd.isNull()) {

                const bytes = entriesEnd.sub(entriesBegin).toUInt32();

                console.log("Array bytes:        ", bytes);

                if (bytes % 0x10 === 0) {
                    console.log("Entry count:        ", bytes / 0x10);
                } else {
                    console.log("[!] Unexpected array size");
                }

                const count = entriesEnd.sub(entriesBegin).toUInt32() / 0x10;

                for (let i = 0; i < count; i++) {
                    const slot = entriesBegin.add(i * 0x10);
                    const entry = slot.readPointer();

                    if (entry.isNull())
                        continue;

                    const lookupId = entry.add(0xc8).readU32();
                    const mappedId = entry.add(0xcc).readS32();
                    const tokB = entry.add(0x58).readPointer();
                    const tokE = entry.add(0x60).readPointer();
                    const cache1 = entry.add(0x00).readU64();
                    const cache2 = entry.add(0x08).readU64();
                    const cache3 = entry.add(0x10).readU64();
                    const kindsection = entry.add(0x20).readU64();
                    const idsB = entry.add(0x40).readPointer();
                    const idsE = entry.add(0x48).readPointer();
                    const idL = idsE.sub(idsB);

                    const expressionBegin =
                        entry.add(0x58).readPointer();

                    const expressionEnd =
                        entry.add(0x60).readPointer();

                    console.log(
                        `[${i}] Entry=${entry}`,
                        "lookupId=" + lookupId,
                        "mappedId=" + mappedId,
                        "tokenBegin=" + tokB,
                        "tokenEnd=" + tokE,
                        "cache1=" + cache1,
                        "cache2=" + cache2,
                        "cache3=" + cache3,
                        "kindsec=" + kindsection,
                        "idsb:" + idsB,
                        "idse:" + idsE,
                        "idlen:" + idL,
                        "expressionBegin=" + expressionBegin,
                        "expressionEnd=" + expressionEnd
                    );
                }
                const countr = rmend.sub(rmbegin).toUInt32() / 0x10;
                for (let i = 0; i < countr; i++) {
                    const slot = rmbegin.add(i * 0x10);
                    const entry = slot.readPointer();

                    if (entry.isNull())
                        continue;

                    const lookupId = entry.add(0xc8).readU32();
                    const mappedId = entry.add(0xcc).readS32();
                    const tokB = entry.add(0x58).readPointer();
                    const tokE = entry.add(0x60).readPointer();
                    const cache1 = entry.add(0x00).readU64();
                    const cache2 = entry.add(0x08).readU64();
                    const cache3 = entry.add(0x10).readU64();
                    const kindsection = entry.add(0x20).readU64();
                    const idsB = entry.add(0x40).readPointer();
                    const idsE = entry.add(0x48).readPointer();
                    const idL = idsE.sub(idsB);

                    const expressionBegin =
                        entry.add(0x58).readPointer();

                    const expressionEnd =
                        entry.add(0x60).readPointer();

                    console.log(
                        `[${i}] Entry=${entry}`,
                        "lookupId=" + lookupId,
                        "mappedId=" + mappedId,
                        "tokenBegin=" + tokB,
                        "tokenEnd=" + tokE,
                        "cache1=" + cache1,
                        "cache2=" + cache2,
                        "cache3=" + cache3,
                        "kindsec=" + kindsection,
                        "idsb:" + idsB,
                        "idse:" + idsE,
                        "idlen:" + idL,
                        "expressionBegin=" + expressionBegin,
                        "expressionEnd=" + expressionEnd
                    );
                }
            }

        } catch (e) {
            console.log("[!] Memory read failed:", e);
        }
    },
    onLeave(retval) {
        const requestContext = this.req;

            // RequestContext + 0x40 = EvaluationContext*
            const evaluationContext =
                requestContext.add(0x40).readPointer();

            if (evaluationContext.isNull()) {
                console.log("[-] Null EvaluationContext");
                return;
            }

            // EvaluationContext + 0x10 = EvaluationData*
            const data =
                evaluationContext.add(0x10).readPointer();

            if (data.isNull()) {
                console.log("[-] Null EvaluationData");
                return;
            }

            // EvaluationData + 0xd0 / + 0xd8
            const entriesBegin =
                data.add(0xd0).readPointer();

            const entriesEnd =
                data.add(0xd8).readPointer();
            
            const rmbegin = data.add(0xf8).readPointer();
            const rmend = data.add(0x100).readPointer();

            console.log("\n========== exec_parser_cal ==========");
            console.log("RequestContext:     ", requestContext);
            console.log("EvaluationContext:  ", evaluationContext);
            console.log("EvaluationData:     ", data);
            console.log("entriesBegin:       ", entriesBegin);
            console.log("entriesEnd:         ", entriesEnd);
            console.log("rmb:", rmbegin);
            console.log("rme:",rmend);

            if (!entriesBegin.isNull() &&
                !entriesEnd.isNull()) {

                const bytes = entriesEnd.sub(entriesBegin).toUInt32();

                console.log("Array bytes:        ", bytes);

                if (bytes % 0x10 === 0) {
                    console.log("Entry count:        ", bytes / 0x10);
                } else {
                    console.log("[!] Unexpected array size");
                }

                const count = entriesEnd.sub(entriesBegin).toUInt32() / 0x10;

                for (let i = 0; i < count; i++) {
                    const slot = entriesBegin.add(i * 0x10);
                    const entry = slot.readPointer();

                    if (entry.isNull())
                        continue;

                    const lookupId = entry.add(0xc8).readU32();
                    const mappedId = entry.add(0xcc).readS32();
                    const tokB = entry.add(0x58).readPointer();
                    const tokE = entry.add(0x60).readPointer();
                    const cache1 = entry.add(0x00).readU64();
                    const cache2 = entry.add(0x08).readU64();
                    const cache3 = entry.add(0x10).readU64();
                    const kindsection = entry.add(0x20).readU64();
                    const idsB = entry.add(0x40).readPointer();
                    const idsE = entry.add(0x48).readPointer();
                    const idL = idsE.sub(idsB);

                    const expressionBegin =
                        entry.add(0x58).readPointer();

                    const expressionEnd =
                        entry.add(0x60).readPointer();

                    console.log(
                        `[${i}] Entry=${entry}`,
                        "lookupId=" + lookupId,
                        "mappedId=" + mappedId,
                        "tokenBegin=" + tokB,
                        "tokenEnd=" + tokE,
                        "cache1=" + cache1,
                        "cache2=" + cache2,
                        "cache3=" + cache3,
                        "kindsec=" + kindsection,
                        "idsb:" + idsB,
                        "idse:" + idsE,
                        "idlen:" + idL,
                        "expressionBegin=" + expressionBegin,
                        "expressionEnd=" + expressionEnd
                    );
                }
                const countr = rmend.sub(rmbegin).toUInt32() / 0x10;
                for (let i = 0; i < countr; i++) {
                    const slot = rmbegin.add(i * 0x10);
                    const entry = slot.readPointer();

                    if (entry.isNull())
                        continue;

                    const lookupId = entry.add(0xc8).readU32();
                    const mappedId = entry.add(0xcc).readS32();
                    const tokB = entry.add(0x58).readPointer();
                    const tokE = entry.add(0x60).readPointer();
                    const cache1 = entry.add(0x00).readU64();
                    const cache2 = entry.add(0x08).readU64();
                    const cache3 = entry.add(0x10).readU64();
                    const kindsection = entry.add(0x20).readU64();
                    const idsB = entry.add(0x40).readPointer();
                    const idsE = entry.add(0x48).readPointer();
                    const idL = idsE.sub(idsB);

                    const expressionBegin =
                        entry.add(0x58).readPointer();

                    const expressionEnd =
                        entry.add(0x60).readPointer();

                    console.log(
                        `[${i}] Entry=${entry}`,
                        "lookupId=" + lookupId,
                        "mappedId=" + mappedId,
                        "tokenBegin=" + tokB,
                        "tokenEnd=" + tokE,
                        "cache1=" + cache1,
                        "cache2=" + cache2,
                        "cache3=" + cache3,
                        "kindsec=" + kindsection,
                        "idsb:" + idsB,
                        "idse:" + idsE,
                        "idlen:" + idL,
                        "expressionBegin=" + expressionBegin,
                        "expressionEnd=" + expressionEnd
                    );
                }
            }
        send({
                event: "leave",
                id: this.callId,
                time: Date.now(),
                retval: retval.toString()
        });
    }
});

"""

session = frida.attach(PID)
script = session.create_script(JS)

def on_message(message, data):
    if message["type"] == "send":
        print(json.dumps(message["payload"], indent=2))
    else:
        print("Frida message:", message)

script.on("message", on_message)
script.load()

print("Tracing. Trigger the relevant operation in the target app.")
print("Press Ctrl+C to stop.")

try:
    threading.Event().wait()
except KeyboardInterrupt:
    script.unload()
    session.detach()
    print("Detached.")