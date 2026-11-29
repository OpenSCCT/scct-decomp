// versus_d3dx_get_feature_flags.cpp -- D3DX processor feature query

unsigned get_feature_flags();

// get_feature_flags
// Returns the processor feature bits the 3DNow! table installer tests. The CPUID sequence is
// one __asm block; the two vendor strings are C++ locals it compares.
unsigned get_feature_flags()
{
    unsigned result;
    unsigned signature;
    char vendor[13] = "UnknownVendr";
    char vendorAMD[13] = "AuthenticAMD";

    __asm {
        xor eax, eax
        xor ebx, ebx
        xor ecx, ecx
        xor edx, edx
        cpuid
        mov result, 1
        xor eax, eax
        cpuid
        mov dword ptr [vendor], ebx
        mov dword ptr [vendor + 4], edx
        mov dword ptr [vendor + 8], ecx
        test eax, eax
        je done
        or result, 2
        mov eax, 1
        cpuid
        mov signature, eax
        mov ecx, 0x800000
        and ecx, edx
        neg ecx
        sbb ecx, ecx
        and ecx, 0x20
        or result, ecx
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000000
        jbe done
        or result, 4
        mov eax, 0x80000001
        cpuid
        mov ecx, 0x80000000
        and ecx, edx
        neg ecx
        sbb ecx, ecx
        and ecx, 0x80
        or result, ecx
        lea esi, vendorAMD
        lea edi, vendor
        mov ecx, 12
        cld
        repe cmpsb
        jne done
        mov ecx, 0x40000000
        and ecx, edx
        neg ecx
        sbb ecx, ecx
        and ecx, 0x100
        or result, ecx
        mov ecx, 0x400000
        and ecx, edx
        neg ecx
        sbb ecx, ecx
        and ecx, 0x200
        or result, ecx
        jmp done
    done:
    }
    return result;
}
