// versus_program_size_link.cpp -- stands for the rest of the program at a link
//
// Context for the link, never a unit of its own. The link-time inliner of 13.00.9466 lowers the size
// up to which it expands a callee as the program grows, in steps. Retail is a program of three
// megabytes of code; a link of a few functions is far below that. The functions here have no meaning
// and nothing calls them. They only make the program large enough for the limits retail had.
void OtherWork();       // name invented

#define WORK_10  OtherWork(); OtherWork(); OtherWork(); OtherWork(); OtherWork(); \
                 OtherWork(); OtherWork(); OtherWork(); OtherWork(); OtherWork();
#define WORK_100 WORK_10 WORK_10 WORK_10 WORK_10 WORK_10 WORK_10 WORK_10 WORK_10 WORK_10 WORK_10
#define OTHER(Name) void Name() { WORK_100 WORK_100 WORK_100 }
#define OTHER_10(Name) OTHER(Name##0) OTHER(Name##1) OTHER(Name##2) OTHER(Name##3) OTHER(Name##4) \
                       OTHER(Name##5) OTHER(Name##6) OTHER(Name##7) OTHER(Name##8) OTHER(Name##9)
#define OTHER_100(Name) OTHER_10(Name##0) OTHER_10(Name##1) OTHER_10(Name##2) OTHER_10(Name##3) \
                        OTHER_10(Name##4) OTHER_10(Name##5) OTHER_10(Name##6) OTHER_10(Name##7) \
                        OTHER_10(Name##8) OTHER_10(Name##9)
#define OTHER_1000(Name) OTHER_100(Name##0) OTHER_100(Name##1) OTHER_100(Name##2) \
                         OTHER_100(Name##3) OTHER_100(Name##4) OTHER_100(Name##5) \
                         OTHER_100(Name##6) OTHER_100(Name##7) OTHER_100(Name##8) OTHER_100(Name##9)

OTHER_100(OtherCodeA)
OTHER_100(OtherCodeB)
OTHER_100(OtherCodeC)
OTHER_100(OtherCodeD)
OTHER_100(OtherCodeE)
OTHER_100(OtherCodeF)
OTHER_100(OtherCodeG)
OTHER_100(OtherCodeH)
OTHER_100(OtherCodeI)
OTHER_100(OtherCodeJ)
OTHER_100(OtherCodeK)
OTHER_100(OtherCodeL)
OTHER_100(OtherCodeM)
OTHER_100(OtherCodeN)
OTHER_100(OtherCodeO)
OTHER_100(OtherCodeP)
