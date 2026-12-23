// replication_actor_replication.cpp -- AActor::GetOptimizedRepList
#include "../../net/replication_helpers.h"

// Actor.uc's EPhysics and EDrawType: only the values the list tests.
enum { PHYS_Falling = 2, PHYS_Rotating = 3 };
enum { DT_Mesh = 2, DT_StaticMesh = 8, DT_StaticMeshInstance = 10 };

// Engine.Actor.AnimRep
struct FAnimRep {
    FName AnimSequence;
    BYTE AnimLoop;
    BYTE AnimRate;
    BYTE AnimFrame;
    BYTE TweenRate;
};

inline UBOOL NEQ(BITFIELD A, BITFIELD B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

// Floats are compared as bits.
inline UBOOL NEQ(FLOAT &A, FLOAT &B, UPackageMap *, UActorChannel *)
{
    return *(INT *)&A != *(INT *)&B;
}

inline UBOOL NEQ(FName &A, FName &B, UPackageMap *, UActorChannel *)
{
    return *(INT *)&A != *(INT *)&B;
}

// Only the sequence, its rate and its loop flag count as a change.
inline UBOOL NEQ(FAnimRep A, FAnimRep B, UPackageMap *, UActorChannel *)
{
    return *(INT *)&A.AnimSequence != *(INT *)&B.AnimSequence || A.AnimRate != B.AnimRate
        || A.AnimLoop != B.AnimLoop;
}

// AActor::GetOptimizedRepList
INT *AActor::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                 UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(AActor, bBlockNonZeroExtentTraces);
        DOREP(AActor, bBlockZeroExtentTraces);
    }
    if (bNetInitial) {
        DOREP(AActor, bCollideActors);
        DOREP(AActor, bCollideWorld);
        if (Role == ROLE_Authority) {
            DOREP(AActor, bEMFIsOn);
            DOREP(AActor, EMFOpacity);
            DOREP(AActor, EMFIntensity);
            DOREP(AActor, HeatIntensity);
            DOREP(AActor, bUnlit);
            DOREP(AActor, bIgnoreEchelonLighting);
            DOREP(AActor, bIgnoreDynamicEchelonLighting);
            DOREP(AActor, bSpecialLit);
        }
    }
    UBOOL bSkip = bSkipActorPropertyReplication && !bNetInitial;
    if (bSkip)
        return Ptr;
    if (Role == ROLE_Authority) {
        if (bReplicateMovement || bNetInitial) {
            if (RemoteRole != ROLE_AutonomousProxy) {
                UBOOL bDetached = 0;
                if (!bCompressedPosition && !Base && ((AActor *)Recent)->Base) {
                    DOREP_ITEM(AActor, Location, 1);
                    bDetached = 1;
                }
                if (Base && !Base->bWorldGeometry) {
                    DOREP(AActor, RelativeLocation);
                    DOREP(AActor, RelativeRotation);
                    DOREP(AActor, AttachmentBone);
                    if (!bCompressedPosition && !((AActor *)Recent)->Base) {
                        DOREP(AActor, Location);
                    }
                } else if (!bCompressedPosition
                           && (RemoteRole < ROLE_SimulatedProxy || bNetInitial
                               || bUpdateSimulatedPosition)) {
                    if (!bNetInitial && !bDetached) {
                        DOREP(AActor, Location);
                    }
                    if ((DrawType == DT_Mesh || DrawType == DT_StaticMesh
                         || DrawType == DT_StaticMeshInstance)
                        && (!bNetInitial || !bNetInitialRotation)) {
                        DOREP(AActor, Rotation);
                    }
                }
                if (Physics == PHYS_Rotating) {
                    DOREP(AActor, bFixedRotationDir);
                    DOREP(AActor, bRotateToDesired);
                    DOREP(AActor, RotationRate);
                    DOREP(AActor, DesiredRotation);
                }
                if (RemoteRole == ROLE_SimulatedProxy) {
                    if (!bCompressedPosition && (bNetInitial || bUpdateSimulatedPosition)) {
                        DOREP(AActor, Velocity);
                    }
                    if (bNetInitial) {
                        DOREP(AActor, Physics);
                    }
                } else {
                    DOREP(AActor, Physics);
                    if (Physics == PHYS_Falling) {
                        DOREP(AActor, Velocity);
                    }
                }
            } else if (bNetInitial && (DrawType == DT_Mesh || DrawType == DT_StaticMesh
                                       || DrawType == DT_StaticMeshInstance)) {
                DOREP(AActor, Rotation);
            }
        }
        if (bNetInitial && (!bNetOwner || !bClientAnim)) {
            DOREP_OBJECT(AActor, AmbientSound);
            if (AmbientSound) {
                DOREP(AActor, SoundRadius);
                DOREP(AActor, SoundVolume);
                DOREP(AActor, SoundPitch);
                DOREP(AActor, SoundOcclusion);
            }
        }
        if (bNetDirty) {
            DOREP(AActor, DrawScale);
            DOREP(AActor, DrawType);
            DOREP_OBJECT(AActor, RepSkin);
            if (bCollideActors || bCollideWorld) {
                DOREP(AActor, bProjTarget);
                DOREP(AActor, bBlockActors);
                DOREP(AActor, bBlockPlayers);
            }
            if (!bSkipActorPropertyReplication) {
                if (bNetOwner) {
                    DOREP_OBJECT(AActor, Owner);
                }
                if (bReplicateInstigator) {
                    DOREP(AActor, Instigator);
                }
            }
            if (DrawType == DT_Mesh) {
                if (!bNoRepMesh) {
                    DOREP_OBJECT(AActor, Mesh);
                }
                if (bReplicateAnimations) {
                    DOREP_ITEM(AActor, SimAnim,
                               NEQ((FAnimRep &)SimAnim, (FAnimRep &)((AActor *)Recent)->SimAnim,
                                   Map, Channel));
                }
            } else if (DrawType == DT_StaticMesh && bNetInitial) {
                DOREP_OBJECT(AActor, StaticMesh);
            }
            DOREP(AActor, LightType);
            if (LightType) {
                DOREP(AActor, LightEffect);
                DOREP(AActor, LightBrightness);
                DOREP(AActor, LightHue);
                DOREP(AActor, LightSaturation);
                DOREP(AActor, LightRadius);
                DOREP(AActor, LightPeriod);
                DOREP(AActor, LightPhase);
                DOREP(AActor, EchelonRange);
                DOREP(AActor, SpotHeight);
                DOREP(AActor, SpotWidth);
            }
            DOREP(AActor, bSpecialLit);
            DOREP(AActor, UsesLightBeam);
            if (UsesLightBeam) {
                DOREP_OBJECT(AActor, LightBeamMesh);
                DOREP(AActor, LightBeamFalloffScale);
                DOREP(AActor, LightBeamInitialAlpha);
            }
        }
        if (bNetInitial) {
            DOREP(AActor, bHidden);
            DOREP(AActor, Role);
            DOREP(AActor, RemoteRole);
            DOREP(AActor, bNetOwner);
            DOREP(AActor, bTearOff);
        }
    }
    return Ptr;
}

// Scaffolding for the link, not part of the unit.
INT *Driver_replication(BYTE *Recent, INT *Ptr, UPackageMap *Map, UActorChannel *Channel, AActor *A)
{
    return A->AActor::GetOptimizedRepList(Recent, 0, Ptr, Map, Channel);
}
