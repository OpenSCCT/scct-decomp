// program_size_middle_link.cpp -- stands for part of the rest of the program at a link
//
//
//
//
//
// Context for the link, never a unit of its own: core/program_size_link.cpp with half its size,
// for functions that match at a middle step of the inliner's limit. The functions have no meaning
// and nothing calls them.
// FAKEMATCH: the original is the rest of the Versus program.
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
