// missing-return-202c.slang

// Since Slang 202c, a non-void function that can finish without executing a
// `return` is an unconditional error on every target, instead of the warning
// it used to be on the targets that allow missing returns. The error comes
// from the lowering-time check, so compiling for a target that already
// rejected missing returns (e.g. spirv) no longer also prints the old warning
// (the exhaustive annotation check fails on any extra diagnostic).

//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std 202c
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std 202c -target hlsl
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std 202c -target cpp
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std 202c -target spirv
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std next -target hlsl

RWStructuredBuffer<uint> out;

uint func(uint x)
/*CHECK:
     ^^^^ error E41009
     ^^^^ non-void function must return in all cases
*/
{
    if (x > 0)
        return 1;
}

[shader("compute")]
void computeMain() { out[0] = func(0); }
