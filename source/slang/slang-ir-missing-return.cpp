// ir-missing-return.cpp
#include "slang-ir-missing-return.h"

#include "core/slang-type-text-util.h"
#include "slang-compiler.h"
#include "slang-ir-insts.h"
#include "slang-ir.h"
#include "slang-rich-diagnostics.h"

namespace Slang
{

class DiagnosticSink;
struct IRModule;

// Returns false if compilation target does not allow and errors out(i.e. during downstream
// compilation) on missing returns. Only modules on language versions before 202c consult the
// target; from 202c on, the omission is an error everywhere.
static bool doesTargetAllowMissingReturns(CodeGenTarget target)
{
    if (isKhronosTarget(target) || isWGPUTarget(target))
    {
        return false;
    }

    return true;
}

static void diagnoseMissingReturn(
    IRMissingReturn* missingReturn,
    DiagnosticSink* sink,
    CodeGenTarget target,
    bool diagnoseWarning,
    SlangLanguageVersion languageVersion)
{
    if (languageVersion >= SLANG_LANGUAGE_VERSION_202C)
    {
        // Slang 202c and later reject a missing return on every target, so there is no
        // target to name in the message.
        sink->diagnose(Diagnostics::MissingReturnError{
            .targetClause = String(),
            .location = missingReturn->sourceLoc,
        });
    }
    else if (doesTargetAllowMissingReturns(target))
    {
        if (diagnoseWarning)
        {
            sink->diagnose(Diagnostics::MissingReturn{.location = missingReturn->sourceLoc});
        }
    }
    else
    {
        StringBuilder targetClause;
        targetClause << " for target '"
                     << TypeTextUtil::getCompileTargetName(SlangCompileTarget(target)) << "'";
        sink->diagnose(Diagnostics::MissingReturnError{
            .targetClause = targetClause.produceString(),
            .location = missingReturn->sourceLoc,
        });
    }
}

void checkForMissingReturnsRec(
    IRInst* inst,
    DiagnosticSink* sink,
    CodeGenTarget target,
    bool diagnoseWarning,
    SlangLanguageVersion languageVersion)
{
    if (auto code = as<IRGlobalValueWithCode>(inst))
    {
        for (auto block : code->getBlocks())
        {
            auto terminator = block->getTerminator();

            if (auto missingReturn = as<IRMissingReturn>(terminator))
            {
                diagnoseMissingReturn(
                    missingReturn,
                    sink,
                    target,
                    diagnoseWarning,
                    languageVersion);
            }
        }
    }

    for (auto childInst : inst->getDecorationsAndChildren())
    {
        checkForMissingReturnsRec(childInst, sink, target, diagnoseWarning, languageVersion);
    }
}

void checkForMissingReturns(
    IRModule* module,
    DiagnosticSink* sink,
    CodeGenTarget target,
    bool diagnoseWarning,
    SlangLanguageVersion languageVersion)
{
    // Look for any `missingReturn` instructions
    checkForMissingReturnsRec(
        module->getModuleInst(),
        sink,
        target,
        diagnoseWarning,
        languageVersion);
}

} // namespace Slang
