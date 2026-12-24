// compiled_out_check.h -- assertions that this build compiles out
#ifndef CAMPAIGN_CORE_COMPILED_OUT_CHECK_H
#define CAMPAIGN_CORE_COMPILED_OUT_CHECK_H

__declspec(noreturn) void FailAssert(const char *Expression);

// FAKEMATCH: the original is an assertion macro that leaves no code in this build. How it was compiled
// out is not established. The compiler still sees a branch that never returns, and that decides which
// calls behind it are expanded. Where the assertions stand is inferred from those calls.
#define check(Expression) { if (0) FailAssert(#Expression); }

#endif // CAMPAIGN_CORE_COMPILED_OUT_CHECK_H
