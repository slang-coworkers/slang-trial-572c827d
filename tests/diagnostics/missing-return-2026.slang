// missing-return-2026.slang

// On Slang 2026 and earlier, a non-void function that can finish without
// executing a `return` stays a warning on every target except the Khronos
// and WebGPU ones (see missing-return-2026-spirv.slang for those). The
// unconditional error introduced in Slang 202c must not apply here.

//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std 2026
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std 2026 -target hlsl
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std legacy -target hlsl

RWStructuredBuffer<uint> out;

uint func(uint x)
/*CHECK:
     ^^^^ warning E41010
*/
{
    if (x > 0)
        return 1;
}

[shader("compute")]
void computeMain() { out[0] = func(0); }
