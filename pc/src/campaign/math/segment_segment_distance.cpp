// segment_segment_distance.cpp -- the distance between two segments
#include "core_math.h"

// SegmentToSegmentDistanceSquared: the squared distance between the segment from Start0 to End0 and the one from
// Start1 to End1. S and T receive how far along each of them the nearest places lie. The name is invented.
FLOAT SegmentToSegmentDistanceSquared(const FVector &Start0, const FVector &End0, const FVector &Start1,
                                      const FVector &End1, FLOAT *OutS, FLOAT *OutT)
{
    FVector Diff = Start0 - Start1;
    DOUBLE A00 = (End0 - Start0).SizeSquared();
    DOUBLE A01 = -(End0 - Start0) | (End1 - Start1);
    DOUBLE A11 = (End1 - Start1).SizeSquared();
    DOUBLE B0 = Diff | (End0 - Start0);
    DOUBLE C = Diff.SizeSquared();
    DOUBLE Det = Abs(A00 * A11 - A01 * A01);
    DOUBLE B1, S, T, DistSquared, Tmp;

    if (Det >= 1.e-5f) {
        B1 = -Diff | (End1 - Start1);
        S = A01 * B1 - A11 * B0;
        T = A01 * B0 - A00 * B1;
        if (S >= 0.0) {
            if (S <= Det) {
                if (T >= 0.0) {
                    if (T <= Det) {
                        DOUBLE InvDet = 1.0 / Det;
                        S *= InvDet;
                        T *= InvDet;
                        DistSquared = S * (A00 * S + A01 * T + 2.0 * B0) + T * (A01 * S + A11 * T + 2.0 * B1) + C;
                    } else {
                        T = 1.0;
                        Tmp = A01 + B0;
                        if (Tmp >= 0.0) {
                            S = 0.0;
                            DistSquared = A11 + 2.0 * B1 + C;
                        } else if (-Tmp >= A00) {
                            S = 1.0;
                            DistSquared = A00 + A11 + C + 2.0 * (B1 + Tmp);
                        } else {
                            S = -Tmp / A00;
                            DistSquared = Tmp * S + A11 + 2.0 * B1 + C;
                        }
                    }
                } else {
                    T = 0.0;
                    if (B0 >= 0.0) {
                        S = 0.0;
                        DistSquared = C;
                    } else if (-B0 >= A00) {
                        S = 1.0;
                        DistSquared = A00 + 2.0 * B0 + C;
                    } else {
                        S = -B0 / A00;
                        DistSquared = B0 * S + C;
                    }
                }
            } else {
                if (T >= 0.0) {
                    if (T <= Det) {
                        S = 1.0;
                        Tmp = A01 + B1;
                        if (Tmp >= 0.0) {
                            T = 0.0;
                            DistSquared = A00 + 2.0 * B0 + C;
                        } else if (-Tmp >= A11) {
                            T = 1.0;
                            DistSquared = A00 + A11 + C + 2.0 * (B0 + Tmp);
                        } else {
                            T = -Tmp / A11;
                            DistSquared = Tmp * T + A00 + 2.0 * B0 + C;
                        }
                    } else {
                        Tmp = A01 + B0;
                        if (-Tmp <= A00) {
                            T = 1.0;
                            if (Tmp >= 0.0) {
                                S = 0.0;
                                DistSquared = A11 + 2.0 * B1 + C;
                            } else {
                                S = -Tmp / A00;
                                DistSquared = Tmp * S + A11 + 2.0 * B1 + C;
                            }
                        } else {
                            S = 1.0;
                            Tmp = A01 + B1;
                            if (Tmp >= 0.0) {
                                T = 0.0;
                                DistSquared = A00 + 2.0 * B0 + C;
                            } else if (-Tmp >= A11) {
                                T = 1.0;
                                DistSquared = A00 + A11 + C + 2.0 * (B0 + Tmp);
                            } else {
                                T = -Tmp / A11;
                                DistSquared = Tmp * T + A00 + 2.0 * B0 + C;
                            }
                        }
                    }
                } else {
                    if (-B0 < A00) {
                        T = 0.0;
                        if (B0 >= 0.0) {
                            S = 0.0;
                            DistSquared = C;
                        } else {
                            S = -B0 / A00;
                            DistSquared = B0 * S + C;
                        }
                    } else {
                        S = 1.0;
                        Tmp = A01 + B1;
                        if (Tmp >= 0.0) {
                            T = 0.0;
                            DistSquared = A00 + 2.0 * B0 + C;
                        } else if (-Tmp >= A11) {
                            T = 1.0;
                            DistSquared = A00 + A11 + C + 2.0 * (B0 + Tmp);
                        } else {
                            T = -Tmp / A11;
                            DistSquared = Tmp * T + A00 + 2.0 * B0 + C;
                        }
                    }
                }
            }
        } else {
            if (T >= 0.0) {
                if (T <= Det) {
                    S = 0.0;
                    if (B1 >= 0.0) {
                        T = 0.0;
                        DistSquared = C;
                    } else if (-B1 >= A11) {
                        T = 1.0;
                        DistSquared = A11 + 2.0 * B1 + C;
                    } else {
                        T = -B1 / A11;
                        DistSquared = B1 * T + C;
                    }
                } else {
                    Tmp = A01 + B0;
                    if (Tmp < 0.0) {
                        T = 1.0;
                        if (-Tmp >= A00) {
                            S = 1.0;
                            DistSquared = A00 + A11 + C + 2.0 * (B1 + Tmp);
                        } else {
                            S = -Tmp / A00;
                            DistSquared = Tmp * S + A11 + 2.0 * B1 + C;
                        }
                    } else {
                        S = 0.0;
                        if (B1 >= 0.0) {
                            T = 0.0;
                            DistSquared = C;
                        } else if (-B1 >= A11) {
                            T = 1.0;
                            DistSquared = A11 + 2.0 * B1 + C;
                        } else {
                            T = -B1 / A11;
                            DistSquared = B1 * T + C;
                        }
                    }
                }
            } else {
                if (B0 < 0.0) {
                    T = 0.0;
                    if (-B0 >= A00) {
                        S = 1.0;
                        DistSquared = A00 + 2.0 * B0 + C;
                    } else {
                        S = -B0 / A00;
                        DistSquared = B0 * S + C;
                    }
                } else {
                    S = 0.0;
                    if (B1 >= 0.0) {
                        T = 0.0;
                        DistSquared = C;
                    } else if (-B1 >= A11) {
                        T = 1.0;
                        DistSquared = A11 + 2.0 * B1 + C;
                    } else {
                        T = -B1 / A11;
                        DistSquared = B1 * T + C;
                    }
                }
            }
        }
    } else {
        if (A01 > 0.0) {
            if (B0 >= 0.0) {
                S = 0.0;
                T = 0.0;
                DistSquared = C;
            } else if (-B0 <= A00) {
                S = -B0 / A00;
                T = 0.0;
                DistSquared = B0 * S + C;
            } else {
                B1 = -Diff | (End1 - Start1);
                S = 1.0;
                Tmp = A00 + B0;
                if (-Tmp >= A01) {
                    T = 1.0;
                    DistSquared = A00 + A11 + C + 2.0 * (A01 + B0 + B1);
                } else {
                    T = -Tmp / A01;
                    DistSquared = A00 + 2.0 * B0 + C + T * (A11 * T + 2.0 * (A01 + B1));
                }
            }
        } else {
            if (-B0 >= A00) {
                S = 1.0;
                T = 0.0;
                DistSquared = A00 + 2.0 * B0 + C;
            } else if (B0 <= 0.0) {
                S = -B0 / A00;
                T = 0.0;
                DistSquared = B0 * S + C;
            } else {
                B1 = -Diff | (End1 - Start1);
                S = 0.0;
                if (B0 >= -A01) {
                    T = 1.0;
                    DistSquared = A11 + 2.0 * B1 + C;
                } else {
                    T = -B0 / A01;
                    DistSquared = C + T * (2.0 * B1 + A11 * T);
                }
            }
        }
    }
    *OutS = S;
    *OutT = T;
    return Abs(DistSquared);
}
