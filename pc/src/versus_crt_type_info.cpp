/* versus_crt_type_info.cpp -- run-time type record of a class; the runtime library owns its code */

/* type_info: the destructor lives in the shared C runtime. The deleting destructor the compiler
 * writes for it (retail 0x283694) is the unit of this file. */
class type_info {
public:
    type_info();
    virtual ~type_info();

private:
    void *CachedName;
    char DecoratedName[4];
};

/* type_info::type_info */
type_info::type_info()
{
}

/* Scaffolding, not part of the unit: an array allocation makes the compiler write the form of the
 * deleting destructor that also handles arrays. */
type_info *Scaffold_NewTypeInfoArray(int count)
{
    return new type_info[count];
}
