// lookup_tables.h -- the tables of numbers of libvorbis 1.0, which the library defines in its headers and sources
#ifndef CAMPAIGN_LIB_VORBIS_LOOKUP_TABLES_H
#define CAMPAIGN_LIB_VORBIS_LOOKUP_TABLES_H

extern float ATH[];
extern float tonemasks[][6][56];
extern double stereo_threshholds[];
extern float FLOOR1_fromdB_INV_LOOKUP[];
extern float hypot_lookup[];
extern float COS_LOOKUP[];
extern float INVSQ_LOOKUP[];
extern float INVSQ2EXP_LOOKUP[];
extern float FROMdB_LOOKUP[];
extern float FROMdB2_LOOKUP[];
extern long INVSQ_LOOKUP_I[];
extern long COS_LOOKUP_I[];
extern int MLOOP_1[];
extern int MLOOP_2[];
extern int MLOOP_3[];
extern float FLOOR1_fromdB_LOOKUP[];
extern long full_quantlist1[];
extern long partial_quantlist1[];
extern float test2_result[];
extern float test3_result[];
extern float test4_result[];
extern float test5_result[];

#endif
