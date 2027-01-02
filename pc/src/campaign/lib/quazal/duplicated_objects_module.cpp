// duplicated_objects_module.cpp -- names the module of the duplicated objects
namespace Quazal {

void NoteModule(const unsigned int *key, unsigned int number);                                 // 0x4d6d00: invented name

extern const unsigned int g_duplicatedObjectsKey;                                            // 0x111ca7d0: invented name

// NoteDuplicatedObjects -- tells that the program uses this module. The name is invented.
void NoteDuplicatedObjects()
{
    NoteModule(&g_duplicatedObjectsKey, 12213);
}

} // namespace Quazal
