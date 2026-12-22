// versus_pending_level_destroy_users.cpp -- an ordinary caller of ~UPendingLevel, as context
//
// Never a unit. Compiled without /GL. The destructor is virtual and keeps the ordinary member
// convention in retail, where the clean-up of the derived constructor passes it the object in ecx.
class UPendingLevel {
public:
    virtual ~UPendingLevel();
};

// Scaffolding for the link, not part of any unit.
void DestroyPendingLevel(UPendingLevel *Level)
{
    Level->UPendingLevel::~UPendingLevel();
}
