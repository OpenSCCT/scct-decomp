// exit_only_objects.cpp -- global objects that start as zeroes and are cleaned up at exit
//
// The start-up code of such an object is one call of atexit. Only the two functions of an object show in the program,
// so its class and its name are invented. The comment gives the offsets of the start function and of the exit function.

// An object with an empty constructor and a destructor of its own. The exit functions are the destructors without
// a call, their sources lie in the other files of this folder.
template<int NUMBER> class CleanedObject {
public:
    CleanedObject() {}
    ~CleanedObject();

private:
    int unk_0;
};

static CleanedObject<1> s_object1;          // 0x7a2050, 0x7b0540
static CleanedObject<2> s_object2;          // 0x7a37e0, 0x7b05c0
static CleanedObject<3> s_object3;          // 0x7a37f0, 0x7b0610
static CleanedObject<4> s_object4;          // 0x7a3840, 0x7b0660
static CleanedObject<5> s_object5;          // 0x7a3850, 0x7b06b0
static CleanedObject<6> s_object6;          // 0x7a38c0, 0x7b0790
static CleanedObject<7> s_object7;          // 0x7a5e20, 0x7b0d40
static CleanedObject<8> s_object8;          // 0x7a5ef0, 0x7b0d90
static CleanedObject<9> s_object9;          // 0x7a5fb0, 0x7b0e50
static CleanedObject<10> s_object10;        // 0x7a5fc0, 0x7b0ec0
static CleanedObject<11> s_object11;        // 0x7a5fd0, 0x7b0f30
static CleanedObject<12> s_object12;        // 0x7a5fe0, 0x7b0fa0
static CleanedObject<13> s_object13;        // 0x7a5ff0, 0x7b1010
static CleanedObject<14> s_object14;        // 0x7a6000, 0x7b1080
static CleanedObject<15> s_object15;        // 0x7a6010, 0x7b10f0
static CleanedObject<16> s_object16;        // 0x7a6020, 0x7b1160
static CleanedObject<17> s_object17;        // 0x7a6030, 0x7b11d0
static CleanedObject<18> s_object18;        // 0x7a6040, 0x7b1240
static CleanedObject<19> s_object19;        // 0x7a6060, 0x7b12c0
static CleanedObject<20> s_object20;        // 0x7a6070, 0x7b1300
static CleanedObject<21> s_object21;        // 0x7a6080, 0x7b1340
static CleanedObject<22> s_object22;        // 0x7a6100, 0x7b1510
static CleanedObject<23> s_object23;        // 0x7a6110, 0x7b1550
static CleanedObject<24> s_object24;        // 0x7a6160, 0x7b1590
static CleanedObject<25> s_object25;        // 0x7a6950, 0x7b1f10
static CleanedObject<26> s_object26;        // 0x7a6bd0, 0x7b21f0
static CleanedObject<27> s_object27;        // 0x7a6be0, 0x7b2260
static CleanedObject<28> s_object28;        // 0x7a6bf0, 0x7b22d0
static CleanedObject<29> s_object29;        // 0x7a6f40, 0x7b2680
static CleanedObject<30> s_object30;        // 0x7a7b20, 0x7b33a0
static CleanedObject<31> s_object31;        // 0x7ab1e0, 0x7b3590
static CleanedObject<32> s_object32;        // 0x7ab200, 0x7b35a0
static CleanedObject<33> s_object33;        // 0x7ab220, 0x7b3650
static CleanedObject<34> s_object34;        // 0x7ab230, 0x7b3600
static CleanedObject<35> s_object35;        // 0x7ab240, 0x7b36a0
static CleanedObject<36> s_object36;        // 0x7ab250, 0x7b36f0
static CleanedObject<37> s_object37;        // 0x7ab260, 0x7b3830
static CleanedObject<38> s_object38;        // 0x7ab270, 0x7b3740
static CleanedObject<39> s_object39;        // 0x7ab280, 0x7b3790
static CleanedObject<40> s_object40;        // 0x7ab290, 0x7b37e0
static CleanedObject<41> s_object41;        // 0x7ab2a0, 0x7b3880
static CleanedObject<42> s_object42;        // 0x7ab2b0, 0x7b38d0
static CleanedObject<43> s_object43;        // 0x7ae030, 0x7b3930
static CleanedObject<44> s_object44;        // 0x7ae040, 0x7b3980
static CleanedObject<45> s_object45;        // 0x7ae050, 0x7b39d0
static CleanedObject<46> s_object46;        // 0x7ae060, 0x7b3a20
static CleanedObject<47> s_object47;        // 0x7ae070, 0x7b3a60
static CleanedObject<48> s_object48;        // 0x7ae080, 0x7b3aa0
static CleanedObject<49> s_object49;        // 0x7ae090, 0x7b3ae0
static CleanedObject<50> s_object50;        // 0x7ae0a0, 0x7b3b20
static CleanedObject<51> s_object51;        // 0x7ae0b0, 0x7b3b60
static CleanedObject<52> s_object52;        // 0x7ae0c0, 0x7b3ba0
static CleanedObject<53> s_object53;        // 0x7ae0d0, 0x7b3be0
static CleanedObject<54> s_object54;        // 0x7ae0e0, 0x7b3c20
static CleanedObject<55> s_object55;        // 0x7ae0f0, 0x7b3ca0
static CleanedObject<56> s_object56;        // 0x7ae100, 0x7b3c60
static CleanedObject<57> s_object57;        // 0x7ae110, 0x7b3ce0
static CleanedObject<58> s_object58;        // 0x7ae120, 0x7b3d20
static CleanedObject<59> s_object59;        // 0x7ae130, 0x7b3d60
static CleanedObject<60> s_object60;        // 0x7ae140, 0x7b3da0
static CleanedObject<61> s_object61;        // 0x7ae150, 0x7b3de0
static CleanedObject<62> s_object62;        // 0x7ae160, 0x7b3e20
static CleanedObject<63> s_object63;        // 0x7ae170, 0x7b3ec0
static CleanedObject<64> s_object64;        // 0x7ae180, 0x7b3f00
static CleanedObject<65> s_object65;        // 0x7ae190, 0x7b3f40
static CleanedObject<66> s_object66;        // 0x7ae1a0, 0x7b3f80
static CleanedObject<67> s_object67;        // 0x7ae1b0, 0x7b3fc0
static CleanedObject<68> s_object68;        // 0x7ae1c0, 0x7b4000
static CleanedObject<69> s_object69;        // 0x7ae1d0, 0x7b4040
static CleanedObject<70> s_object70;        // 0x7ae1e0, 0x7b4080
static CleanedObject<71> s_object71;        // 0x7ae1f0, 0x7b40c0
static CleanedObject<72> s_object72;        // 0x7ae200, 0x7b4100
static CleanedObject<73> s_object73;        // 0x7ae210, 0x7b4140
static CleanedObject<74> s_object74;        // 0x7ae220, 0x7b4180
static CleanedObject<75> s_object75;        // 0x7ae230, 0x7b41c0
static CleanedObject<76> s_object76;        // 0x7ae240, 0x7b4200
static CleanedObject<77> s_object77;        // 0x7ae250, 0x7b4240
static CleanedObject<78> s_object78;        // 0x7ae260, 0x7b4280
static CleanedObject<79> s_object79;        // 0x7ae270, 0x7b42c0
static CleanedObject<80> s_object80;        // 0x7ae280, 0x7b4300
static CleanedObject<81> s_object81;        // 0x7ae290, 0x7b4340
static CleanedObject<82> s_object82;        // 0x7ae2a0, 0x7b4380
static CleanedObject<83> s_object83;        // 0x7ae2b0, 0x7b43c0
static CleanedObject<84> s_object84;        // 0x7ae2c0, 0x7b4400
static CleanedObject<85> s_object85;        // 0x7ae2d0, 0x7b4440
static CleanedObject<86> s_object86;        // 0x7af070, 0x7b4f70
static CleanedObject<87> s_object87;        // 0x7af660, 0x7b5580
static CleanedObject<88> s_object88;        // 0x7b03f0, 0x7b63d0
static CleanedObject<89> s_object89;        // 0x7b0400, 0x7b63e0
static CleanedObject<90> s_object90;        // 0x7b0410, 0x7b63f0
static CleanedObject<91> s_object91;        // 0x7b0420, 0x7b6400
static CleanedObject<92> s_object92;        // 0x7b0430, 0x7b6410
static CleanedObject<93> s_object93;        // 0x7b0440, 0x7b6420
static CleanedObject<94> s_object94;        // 0x7b0530, 0x7b6440
