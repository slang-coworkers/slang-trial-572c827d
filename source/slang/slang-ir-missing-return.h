// slang-ir-missing-return.h
#pragma once

#include "slang.h"

namespace Slang
{
class DiagnosticSink;
struct IRModule;
enum class CodeGenTarget;

/// This IR check pass is performed twice, once during IR lowering(with no code gen target
/// specified) and once during linking(with code gen target specified).
///
/// Some code gen targets allow missing returns while some do not. The first pass, where no target
/// is specified, emit warnings on missing returns, and the second pass may additionally emit errors
/// when compiling for targets that do not support missing returns.
///
/// On the second pass, `diagnoseWarning` is set to false to suppress warnings, ensuring that only
/// errors are emitted. This prevents duplicate warnings from appearing in both passes.
///
/// Starting with Slang 202c, a missing return is an unconditional error on every target, so the
/// rule is a property of the language version rather than of the target. It is enforced on the
/// first pass, which runs per module and knows that module's `languageVersion`; a module
/// diagnosed there fails compilation before linking, which also keeps the byte-code interpreter
/// path (`slangi`) covered. The second pass runs on the linked module, where the defining module
/// of each function is no longer known, so it passes `SLANG_LANGUAGE_VERSION_UNKNOWN` and applies
/// the target-based rule only.
void checkForMissingReturns(
    IRModule* module,
    DiagnosticSink* sink,
    CodeGenTarget target,
    bool diagnoseWarning,
    SlangLanguageVersion languageVersion);

} // namespace Slang
