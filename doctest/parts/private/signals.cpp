#include "doctest/parts/private/prelude.h"
#include "doctest/parts/private/signals.h"
#include "doctest/parts/private/context_state.h"

DOCTEST_SUPPRESS_PRIVATE_WARNINGS_PUSH

#ifndef DOCTEST_CONFIG_DISABLE

namespace doctest {
namespace detail {

#if !defined(DOCTEST_CONFIG_POSIX_SIGNALS) && !defined(DOCTEST_CONFIG_WINDOWS_SEH)
void FatalConditionHandler::reset() { __builtin_trap() /* STUB: not implemented */; }
void FatalConditionHandler::allocateAltStackMem() { __builtin_trap() /* STUB: not implemented */; }
void FatalConditionHandler::freeAltStackMem() { __builtin_trap() /* STUB: not implemented */; }
#else // DOCTEST_CONFIG_POSIX_SIGNALS || DOCTEST_CONFIG_WINDOWS_SEH

#ifdef DOCTEST_PLATFORM_WINDOWS

// There is no 1-1 mapping between signals and windows exceptions.
// Windows can easily distinguish between SO and SigSegV,
// but SigInt, SigTerm, etc are handled differently.
SignalDefs signalDefs[] = {
    {static_cast<DWORD>(EXCEPTION_ILLEGAL_INSTRUCTION), "SIGILL - Illegal instruction signal"},
    {static_cast<DWORD>(EXCEPTION_STACK_OVERFLOW), "SIGSEGV - Stack overflow"},
    {static_cast<DWORD>(EXCEPTION_ACCESS_VIOLATION), "SIGSEGV - Segmentation violation signal"},
    {static_cast<DWORD>(EXCEPTION_INT_DIVIDE_BY_ZERO), "Divide by zero error"},
};

LONG CALLBACK FatalConditionHandler::handleException(PEXCEPTION_POINTERS ExceptionInfo) { __builtin_trap() /* STUB: not implemented */; }

void FatalConditionHandler::allocateAltStackMem() { __builtin_trap() /* STUB: not implemented */; }
void FatalConditionHandler::freeAltStackMem() { __builtin_trap() /* STUB: not implemented */; }

FatalConditionHandler::FatalConditionHandler() { __builtin_trap() /* STUB: not implemented */; }

void FatalConditionHandler::reset() { __builtin_trap() /* STUB: not implemented */; }

FatalConditionHandler::~FatalConditionHandler() { __builtin_trap() /* STUB: not implemented */; }

UINT FatalConditionHandler::prev_error_mode_1;
int FatalConditionHandler::prev_error_mode_2;
unsigned int FatalConditionHandler::prev_abort_behavior;
int FatalConditionHandler::prev_report_mode;
_HFILE FatalConditionHandler::prev_report_file;
void(DOCTEST_CDECL *FatalConditionHandler::prev_sigabrt_handler)(int);
std::terminate_handler FatalConditionHandler::original_terminate_handler;
bool FatalConditionHandler::isSet = false;
ULONG FatalConditionHandler::guaranteeSize = 0;
LPTOP_LEVEL_EXCEPTION_FILTER FatalConditionHandler::previousTop = nullptr;

#else // DOCTEST_PLATFORM_WINDOWS

SignalDefs signalDefs[] = {
    {SIGINT, "SIGINT - Terminal interrupt signal"},
    {SIGILL, "SIGILL - Illegal instruction signal"},
    {SIGFPE, "SIGFPE - Floating point error signal"},
    {SIGSEGV, "SIGSEGV - Segmentation violation signal"},
    {SIGTERM, "SIGTERM - Termination request signal"},
    {SIGABRT, "SIGABRT - Abort (abnormal termination) signal"}
};
static_assert(
    DOCTEST_COUNTOF(signalDefs) == DOCTEST_COUNTOF(FatalConditionHandler::oldSigActions), "arrays should match in size"
);

void FatalConditionHandler::handleSignal(int sig) { __builtin_trap() /* STUB: not implemented */; }

void FatalConditionHandler::allocateAltStackMem() { __builtin_trap() /* STUB: not implemented */; }

void FatalConditionHandler::freeAltStackMem() { __builtin_trap() /* STUB: not implemented */; }

FatalConditionHandler::FatalConditionHandler() { __builtin_trap() /* STUB: not implemented */; }

FatalConditionHandler::~FatalConditionHandler() { __builtin_trap() /* STUB: not implemented */; }

void FatalConditionHandler::reset() { __builtin_trap() /* STUB: not implemented */; }

bool FatalConditionHandler::isSet = false;
struct sigaction FatalConditionHandler::oldSigActions[DOCTEST_COUNTOF(signalDefs)] = {};
stack_t FatalConditionHandler::oldSigStack = {};
size_t FatalConditionHandler::altStackSize = 4 * SIGSTKSZ;
char *FatalConditionHandler::altStackMem = nullptr;

#endif // DOCTEST_PLATFORM_WINDOWS
#endif // DOCTEST_CONFIG_POSIX_SIGNALS || DOCTEST_CONFIG_WINDOWS_SEH

} // namespace detail
} // namespace doctest

#endif // DOCTEST_CONFIG_DISABLE

DOCTEST_SUPPRESS_PRIVATE_WARNINGS_POP
