/* cpu_probes.c -- processor tests. */

int __cdecl sound_probe_cpu_sse(void);

unsigned char __cdecl sound_probe_sse_state(void);

int __cdecl sound_probe_sse_arithmetic(void);

int __stdcall SND_Is_SSE_Supported(void)
{
    if (!sound_probe_cpu_sse())
        return 0;
    else if (!sound_probe_sse_state())
        return 0;
    else
        return sound_probe_sse_arithmetic() ? 1 : 0;
}

/* The two test exports pass outputs for the CPUID and MMX capability flags
   to the same retail detector, whose address is bound by the manifest. */
void __cdecl sound_detect_cpu(unsigned long *pentium, unsigned long *mmx);

unsigned long __stdcall SND_fn_bTestSnd_Pentium(void)
{
    unsigned long pentium, mmx;
    sound_detect_cpu(&pentium, &mmx);
    return pentium;
}

int __stdcall SND_fn_bTestSnd_MMX(void)
{
    unsigned long pentium, mmx;
    sound_detect_cpu(&pentium, &mmx);
    return pentium && mmx;
}
