// missing-return-2026-spirv.slang

// On Slang 2026 and earlier, targets that do not allow missing returns
// (Khronos and WebGPU) still report both the warning from the lowering-time
// check and the target-specific error from the link-time check. The error
// message names the target; this pins that wording for the older language
// versions, where behavior is unchanged.

//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std 2026 -target spirv
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -entry computeMain -stage compute -std legacy -target spirv

RWStructuredBuffer<uint> out;

uint func(uint x)
/*CHECK:
     ^^^^ warning E41010
     ^^^^ error E41009
     ^^^^ non-void function must return in all cases for target
*/
{
    if (x > 0)
        return 1;
}

[shader("compute")]
void computeMain() { out[0] = func(0); }
