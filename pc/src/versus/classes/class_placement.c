/* class_placement.c -- the constructors that the class objects call on storage that is already there

   First the plain objects and materials, then the actors, then the property classes, the vertex
   streams, the particle emitters and the other classes with members of their own. */

#include "../core/global_context.h"
#include "../object/object_records.h"
#include "../object/object_tables.h"

#define PLACE_OBJECT(type) \
    void place_##type(struct object_header *storage) \
    { \
        if (storage) \
            storage->methods = vtable_##type; \
    }

#define PLACE_MATERIAL(type) \
    void place_##type(struct material_header *storage) \
    { \
        if (storage) { \
            storage->flags &= ~12u; \
            storage->unk_28 = 0; \
            storage->unk_2c = 1.0f; \
            storage->object.methods = vtable_##type; \
        } \
    }

PLACE_OBJECT(UAnimNotify)
PLACE_OBJECT(UAnimNotify_DestroyEffect)
PLACE_OBJECT(UAnimNotify_Effect)
PLACE_OBJECT(UAnimNotify_Script)
PLACE_OBJECT(UAnimNotify_Scripted)
PLACE_OBJECT(UAnimNotify_Sound)
PLACE_OBJECT(UAnimNotify_StopSound)
PLACE_OBJECT(UAnimation)
PLACE_OBJECT(UCanvas)
PLACE_OBJECT(UCheatManager)
PLACE_OBJECT(UGUI)
PLACE_OBJECT(UGUIButton)
PLACE_OBJECT(UGUICadre)
PLACE_OBJECT(UGUIChatBox)
PLACE_OBJECT(UGUICheckBox)
PLACE_OBJECT(UGUICheckBoxButton)
PLACE_OBJECT(UGUICircularList)
PLACE_OBJECT(UGUIComboBox)
PLACE_OBJECT(UGUIComponent)
PLACE_OBJECT(UGUIEditBox)
PLACE_OBJECT(UGUIFont)
PLACE_OBJECT(UGUIGFXButton)
PLACE_OBJECT(UGUIHorzGripButton)
PLACE_OBJECT(UGUIHorzList)
PLACE_OBJECT(UGUIHorzScrollBar)
PLACE_OBJECT(UGUIHorzScrollButton)
PLACE_OBJECT(UGUIHorzScrollZone)
PLACE_OBJECT(UGUIImage)
PLACE_OBJECT(UGUILabel)
PLACE_OBJECT(UGUILabelPad)
PLACE_OBJECT(UGUIList)
PLACE_OBJECT(UGUIListBase)
PLACE_OBJECT(UGUIListBox)
PLACE_OBJECT(UGUIListBoxBase)
PLACE_OBJECT(UGUIListFriends)
PLACE_OBJECT(UGUIMOTDInfoBox)
PLACE_OBJECT(UGUIMenuOption)
PLACE_OBJECT(UGUIMultiColumnListBox)
PLACE_OBJECT(UGUIMultiColumnListHeader)
PLACE_OBJECT(UGUIMultiComponent)
PLACE_OBJECT(UGUIMultiPageLabel)
PLACE_OBJECT(UGUIMultiPageLabelBox)
PLACE_OBJECT(UGUINumericEdit)
PLACE_OBJECT(UGUIPage)
PLACE_OBJECT(UGUIPageWaitLaunch)
PLACE_OBJECT(UGUIPanel)
PLACE_OBJECT(UGUIProgressBar)
PLACE_OBJECT(UGUIScrollBarBase)
PLACE_OBJECT(UGUIScrollText)
PLACE_OBJECT(UGUIScrollTextBox)
PLACE_OBJECT(UGUISearchFilterBox)
PLACE_OBJECT(UGUISessionInfoBox)
PLACE_OBJECT(UGUISlider)
PLACE_OBJECT(UGUISpinnerButton)
PLACE_OBJECT(UGUISplitter)
PLACE_OBJECT(UGUITabButton)
PLACE_OBJECT(UGUITabControl)
PLACE_OBJECT(UGUITabPanel)
PLACE_OBJECT(UGUITitleBar)
PLACE_OBJECT(UGUIVertGripButton)
PLACE_OBJECT(UGUIVertList)
PLACE_OBJECT(UGUIVertScrollBar)
PLACE_OBJECT(UGUIVertScrollBarLabel)
PLACE_OBJECT(UGUIVertScrollButton)
PLACE_OBJECT(UGUIVertScrollZone)
PLACE_OBJECT(UI3DL2Listener)
PLACE_OBJECT(UInteraction)
PLACE_OBJECT(UInteractionMaster)
PLACE_OBJECT(UInteractions)
PLACE_OBJECT(ULANErrorHandler)
PLACE_OBJECT(ULevelSummary)
PLACE_OBJECT(UMagmaInteraction)
PLACE_OBJECT(UMatchInfo)
PLACE_OBJECT(UMeshObject)
PLACE_OBJECT(UObject)
PLACE_OBJECT(UObjectExporterT3D)
PLACE_OBJECT(UPersistentData)
PLACE_OBJECT(UPlayerInput)
PLACE_OBJECT(USMapSettings)
PLACE_OBJECT(USMatchInfo)
PLACE_OBJECT(USPlayerProfile)
PLACE_OBJECT(USXBoxLiveRef)
PLACE_OBJECT(UStrategicMap)
PLACE_OBJECT(UmoEditBox)
PLACE_OBJECT(UmoImageListMap)
PLACE_OBJECT(UmoListEditBox)

PLACE_MATERIAL(UColorModifier)
PLACE_MATERIAL(UCombiner)
PLACE_MATERIAL(UConstantColor)
PLACE_MATERIAL(UConstantMaterial)
PLACE_MATERIAL(UEMFChannelTextures)
PLACE_MATERIAL(UEMFTextureModifier)
PLACE_MATERIAL(UEchelonLightingMaterial)
PLACE_MATERIAL(UFadeColor)
PLACE_MATERIAL(UFinalBlend)
PLACE_MATERIAL(UHeatTextureModifier)
PLACE_MATERIAL(ULitSpecularMaterial)
PLACE_MATERIAL(UMaterialSequence)
PLACE_MATERIAL(UMaterialSwitch)
PLACE_MATERIAL(UModifier)
PLACE_MATERIAL(UOpacityModifier)
PLACE_MATERIAL(UParticleMaterial)
PLACE_MATERIAL(UProjectorMaterial)
PLACE_MATERIAL(UProxyBitmapMaterial)
PLACE_MATERIAL(UScriptedTexture)
PLACE_MATERIAL(UShader)
PLACE_MATERIAL(UShadowBitmapMaterial)
PLACE_MATERIAL(USpecialVisionTextureModifier)
PLACE_MATERIAL(UTexCoordMaterial)
PLACE_MATERIAL(UTexCoordSource)
PLACE_MATERIAL(UTexEnvMap)
PLACE_MATERIAL(UTexFriendlyPanner)
PLACE_MATERIAL(UTexMatrix)
PLACE_MATERIAL(UTexModifier)
PLACE_MATERIAL(UTexOscillator)
PLACE_MATERIAL(UTexOscillatorTriggered)
PLACE_MATERIAL(UTexPanner)
PLACE_MATERIAL(UTexPannerTriggered)
PLACE_MATERIAL(UTexRotator)
PLACE_MATERIAL(UTexScaler)
PLACE_MATERIAL(UVertexColor)

/* The constructor of AActor itself. */
static __declspec(noinline) struct actor_header *initialize_actor(struct actor_header *actor)
{
    struct actor_pair *pair = actor->pairs;
    int remaining = 4;

    actor->object.methods = vtable_AActor;
    actor->unk_c8 = 1.0f;
    actor->unk_d4 = 0;
    do {
        unsigned int *end = (unsigned int *)(pair + 1);

        end[-2] = 0;
        end[-1] = 0;
        ++pair;
    } while (--remaining);
    actor->flags &= ~1u;
    return actor;
}

#define PLACE_AS_ACTOR(type) \
    void place_##type(struct actor_header *storage) \
    { \
        if (storage) \
            initialize_actor(storage)->object.methods = vtable_##type; \
    }

static __inline void initialize_emitter_fields(struct emitter_header *emitter)
{
    emitter->unk_32c = 1.0f;
    emitter->unk_338 = 0;
}

static __inline void initialize_projector_fields(struct projector_header *projector)
{
    projector->unk_444 = 1.0f;
    projector->unk_450 = 0;
}

static __inline void initialize_soft_body_field(struct soft_body_actor *actor)
{
    actor->actor.unk_2d9 = 13;
}

/* The base subclass installs its table before initializing its own members.
   A derived subclass installs its table after the base member initialization. */
#define PLACE_BASE_ACTOR(type, record, initialize_fields) \
    void place_##type(struct actor_header *storage) \
    { \
        if (storage) { \
            struct record *object = (struct record *)initialize_actor(storage); \
            object->actor.object.methods = vtable_##type; \
            initialize_fields(object); \
        } \
    }

#define PLACE_DERIVED_ACTOR(type, record, initialize_fields) \
    void place_##type(struct actor_header *storage) \
    { \
        if (storage) { \
            struct record *object = (struct record *)initialize_actor(storage); \
            initialize_fields(object); \
            object->actor.object.methods = vtable_##type; \
        } \
    }

PLACE_AS_ACTOR(AAntiPortalActor)
PLACE_AS_ACTOR(ABlockingVolume)
PLACE_AS_ACTOR(ABrush)
PLACE_AS_ACTOR(ACarriedObject)
PLACE_AS_ACTOR(AController)
PLACE_AS_ACTOR(ADecoVolumeObject)
PLACE_AS_ACTOR(ADecoration)
PLACE_AS_ACTOR(ADecorationList)
PLACE_DERIVED_ACTOR(AESBChainActor, soft_body_actor, initialize_soft_body_field)
PLACE_BASE_ACTOR(AESBPatchActor, soft_body_actor, initialize_soft_body_field)
PLACE_BASE_ACTOR(AESBRopeActor, soft_body_actor, initialize_soft_body_field)
PLACE_DERIVED_ACTOR(AESBStripDoorActor, soft_body_actor, initialize_soft_body_field)
PLACE_AS_ACTOR(AESoftBodyActor)
PLACE_AS_ACTOR(AEffects)
PLACE_BASE_ACTOR(AEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(AFileLog)
PLACE_AS_ACTOR(AGameReplicationInfo)
PLACE_AS_ACTOR(AGameStats)
PLACE_AS_ACTOR(AInfo)
PLACE_AS_ACTOR(AInternetInfo)
PLACE_AS_ACTOR(AInventory)
PLACE_AS_ACTOR(AKeypoint)
PLACE_AS_ACTOR(ALevelInfo)
PLACE_AS_ACTOR(ALight)
PLACE_AS_ACTOR(ALineOfSightTrigger)
PLACE_AS_ACTOR(ALocalMessage)
PLACE_AS_ACTOR(AMotionTrackingVision)
PLACE_AS_ACTOR(AMover)
PLACE_AS_ACTOR(AMoverRotating)
PLACE_AS_ACTOR(ANote)
PLACE_AS_ACTOR(APawn)
PLACE_AS_ACTOR(APlayerReplicationInfo)
PLACE_AS_ACTOR(APlayerStart)
PLACE_AS_ACTOR(AProjectile)
PLACE_BASE_ACTOR(AProjector, projector_header, initialize_projector_fields)
PLACE_AS_ACTOR(AReplicationInfo)
PLACE_AS_ACTOR(ASAlarm)
PLACE_AS_ACTOR(ASAmbientSoundTrigger)
PLACE_AS_ACTOR(ASAmmoStock)
PLACE_AS_ACTOR(ASAmmoStockInteraction)
PLACE_AS_ACTOR(ASAnimatedMesh)
PLACE_AS_ACTOR(ASBackPackInteraction)
PLACE_AS_ACTOR(ASBasePawn)
PLACE_AS_ACTOR(ASBasicGamePlayObject)
PLACE_DERIVED_ACTOR(ASBloodSplat, projector_header, initialize_projector_fields)
PLACE_AS_ACTOR(ASBombTargetInteraction)
PLACE_AS_ACTOR(ASBombTargetObjectiveTrigger)
PLACE_DERIVED_ACTOR(ASBulletImpact, projector_header, initialize_projector_fields)
PLACE_AS_ACTOR(ASCamNetwork)
PLACE_AS_ACTOR(ASCamera)
PLACE_DERIVED_ACTOR(ASChaffeEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASComputerInteraction)
PLACE_AS_ACTOR(ASComputerObjectiveTrigger)
PLACE_AS_ACTOR(ASCoronaLight)
PLACE_AS_ACTOR(ASDamageVolume)
PLACE_AS_ACTOR(ASDisk)
PLACE_DERIVED_ACTOR(ASDouilleEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASExtincteur)
PLACE_DERIVED_ACTOR(ASExtincteurEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASFireTrace)
PLACE_AS_ACTOR(ASFlag)
PLACE_AS_ACTOR(ASFlagDropZone)
PLACE_AS_ACTOR(ASFlagDropZoneInteraction)
PLACE_AS_ACTOR(ASFlaque)
PLACE_DERIVED_ACTOR(ASFlareCourseEmitter, emitter_header, initialize_emitter_fields)
PLACE_DERIVED_ACTOR(ASFlareEmitter, emitter_header, initialize_emitter_fields)
PLACE_DERIVED_ACTOR(ASFlashBang, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASFlashGen)
PLACE_AS_ACTOR(ASFlashLight)
PLACE_AS_ACTOR(ASFlashLight_FragGrenade)
PLACE_DERIVED_ACTOR(ASFragLaunchEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASGPOControl)
PLACE_AS_ACTOR(ASGadBackPack)
PLACE_AS_ACTOR(ASGadBomb)
PLACE_AS_ACTOR(ASGadCamNetwork)
PLACE_AS_ACTOR(ASGadChaffeGrenade)
PLACE_AS_ACTOR(ASGadFlareLauncher)
PLACE_AS_ACTOR(ASGadFlashBang)
PLACE_AS_ACTOR(ASGadFragGrenade)
PLACE_AS_ACTOR(ASGadGasMask)
PLACE_AS_ACTOR(ASGadGrenLauncher)
PLACE_AS_ACTOR(ASGadHeartBeatSensor)
PLACE_AS_ACTOR(ASGadNoiseEmitter)
PLACE_AS_ACTOR(ASGadPhosphoLauncher)
PLACE_AS_ACTOR(ASGadSmokeGrenade)
PLACE_AS_ACTOR(ASGadTazerLauncher)
PLACE_AS_ACTOR(ASGadTorche)
PLACE_AS_ACTOR(ASGadTorcheLaser)
PLACE_AS_ACTOR(ASGadget)
PLACE_AS_ACTOR(ASGameMessages)
PLACE_AS_ACTOR(ASGamePlayObject)
PLACE_AS_ACTOR(ASGoggle)
PLACE_AS_ACTOR(ASGoggleBeam)
PLACE_DERIVED_ACTOR(ASGrenadeExplosion, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASHealMateInteraction)
PLACE_AS_ACTOR(ASImpactEffectBase)
PLACE_AS_ACTOR(ASImpactEffectShocker)
PLACE_AS_ACTOR(ASImpactEffectShockerMetal)
PLACE_AS_ACTOR(ASImpactManager)
PLACE_AS_ACTOR(ASInfirmary)
PLACE_AS_ACTOR(ASInteractObject)
PLACE_AS_ACTOR(ASInteractionManager)
PLACE_AS_ACTOR(ASInterrupteur)
PLACE_AS_ACTOR(ASLaserBeam)
PLACE_AS_ACTOR(ASLaserBeam_MineLaser)
PLACE_DERIVED_ACTOR(ASLaserProjector, projector_header, initialize_projector_fields)
PLACE_AS_ACTOR(ASLaserTrigger)
PLACE_AS_ACTOR(ASLeaveInteraction)
PLACE_AS_ACTOR(ASLift)
PLACE_AS_ACTOR(ASLiftDoor)
PLACE_AS_ACTOR(ASLogManager)
PLACE_AS_ACTOR(ASMagicEvent)
PLACE_AS_ACTOR(ASMateInteraction)
PLACE_AS_ACTOR(ASMineLaser)
PLACE_AS_ACTOR(ASMinePiegeSpy)
PLACE_AS_ACTOR(ASMinePoison)
PLACE_AS_ACTOR(ASMineProx)
PLACE_AS_ACTOR(ASMineProxInteraction)
PLACE_AS_ACTOR(ASMines)
PLACE_AS_ACTOR(ASMission)
PLACE_AS_ACTOR(ASMotionTrackingVision)
PLACE_AS_ACTOR(ASMuzzleFlash)
PLACE_AS_ACTOR(ASMuzzleSticky)
PLACE_AS_ACTOR(ASNoiseEmitter)
PLACE_AS_ACTOR(ASNotifyNoise)
PLACE_AS_ACTOR(ASObjective)
PLACE_AS_ACTOR(ASObjectiveTrigger)
PLACE_AS_ACTOR(ASOrientableObject)
PLACE_AS_ACTOR(ASPAWNDEFENSE)
PLACE_AS_ACTOR(ASPawnAttaque)
PLACE_DERIVED_ACTOR(ASPhosphoEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASPickupInteraction)
PLACE_AS_ACTOR(ASPlayerCam)
PLACE_DERIVED_ACTOR(ASPoisonEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASPresDetector)
PLACE_AS_ACTOR(ASProjChaffe)
PLACE_AS_ACTOR(ASProjFlare)
PLACE_AS_ACTOR(ASProjFlashBang)
PLACE_AS_ACTOR(ASProjFrag)
PLACE_AS_ACTOR(ASProjGrenade)
PLACE_AS_ACTOR(ASProjMarqueurSpy)
PLACE_AS_ACTOR(ASProjPhospho)
PLACE_AS_ACTOR(ASProjSmoke)
PLACE_AS_ACTOR(ASProjoFixe)
PLACE_AS_ACTOR(ASRJ45Checker)
PLACE_AS_ACTOR(ASRemoveSpyBulletInteraction)
PLACE_AS_ACTOR(ASSavedMove)
PLACE_AS_ACTOR(ASShareObjectInteraction)
PLACE_DERIVED_ACTOR(ASSmokeEmitter, emitter_header, initialize_emitter_fields)
PLACE_DERIVED_ACTOR(ASSmokeLaunchEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASSprinkler)
PLACE_AS_ACTOR(ASSpyBulletLauncher)
PLACE_AS_ACTOR(ASStickyCam)
PLACE_DERIVED_ACTOR(ASStickyCamEmitter, emitter_header, initialize_emitter_fields)
PLACE_AS_ACTOR(ASStickyCamInteraction)
PLACE_AS_ACTOR(ASTazerEmitter)
PLACE_AS_ACTOR(ASTeamInfo)
PLACE_AS_ACTOR(ASTriggerInteraction)
PLACE_AS_ACTOR(ASTriggerLight)
PLACE_AS_ACTOR(ASVitre)
PLACE_AS_ACTOR(ASVolumetricSensor)
PLACE_AS_ACTOR(ASWeapon)
PLACE_AS_ACTOR(ASWeaponAttaque)
PLACE_AS_ACTOR(ASWeaponDefense)
PLACE_AS_ACTOR(ASWeaponDefenseDummy)
PLACE_AS_ACTOR(ASWeaponDefenseDummy_Shotgun)
PLACE_AS_ACTOR(ASWeaponDefenseDummy_Uzi)
PLACE_AS_ACTOR(ASWeaponDefense_Shotgun)
PLACE_AS_ACTOR(ASWeaponDefense_Uzi)
PLACE_DERIVED_ACTOR(AShadowProjector, projector_header, initialize_projector_fields)
PLACE_AS_ACTOR(ASkyZoneInfo)
PLACE_AS_ACTOR(AStaticMeshActor)
PLACE_AS_ACTOR(ATeamInfo)
PLACE_AS_ACTOR(ATrigger)
PLACE_AS_ACTOR(ATriggers)
PLACE_AS_ACTOR(AVolume)
PLACE_AS_ACTOR(AZoneInfo)

void place_AActor(struct actor_header *storage)
{
    if (storage)
        initialize_actor(storage);
}

static __inline void empty_array(struct dynamic_array *array)
{
    array->data = 0;
    array->count = 0;
    array->capacity = 0;
}

#define PLACE_PROPERTY(type) \
    void place_##type(struct property_header *property) \
    { \
        if (property) { \
            property->field.super_field = 0; \
            property->array_dimension = 1; \
            property->constructor_link_next = 0; \
            property->field.object.methods = vtable_##type; \
        } \
    }

#define PLACE_VERTEX_STREAM(type, vertex_stride, format_id) \
    void place_##type(struct vertex_stream *stream) \
    { \
        if (stream) { \
            stream->stride = vertex_stride; \
            stream->unk_30 = 0; \
            stream->format = format_id; \
            stream->object.methods = vtable_##type; \
            empty_array(&stream->vertices); \
        } \
    }

/* The empty box: its lower corner lies one above its upper corner. */
static __inline void initialize_particle_fields(struct particle_emitter *emitter)
{
    emitter->box_minimum.x = 1.0f;
    emitter->box_maximum.x = 0.0f;
}

#define PLACE_PARTICLE(type) \
    void place_##type(struct particle_emitter *emitter) \
    { \
        if (emitter) { \
            initialize_particle_fields(emitter); \
            emitter->object.methods = vtable_##type; \
        } \
    }

void place_UParticleEmitter(struct particle_emitter *emitter)
{
    if (emitter) {
        emitter->object.methods = vtable_UParticleEmitter;
        initialize_particle_fields(emitter);
    }
}

#define PLACE_ARRAY(type, record, base, member) \
    void place_##type(struct record *storage) \
    { \
        if (storage) { \
            storage->base.methods = vtable_##type; \
            empty_array(&storage->member); \
        } \
    }

void place_UMeshAnimation(struct mesh_animation *animation)
{
    if (animation) {
        animation->object.methods = vtable_UMeshAnimation;
        empty_array(&animation->ref_bones);
        empty_array(&animation->moves);
        empty_array(&animation->anim_seqs);
    }
}

void place_UTextBufferFactory(struct text_buffer_factory *factory)
{
    if (factory) {
        empty_array(&factory->description);
        empty_array(&factory->in_context_command);
        empty_array(&factory->out_of_context_command);
        factory->object.methods = vtable_UTextBufferFactory;
    }
}

static __forceinline void copy_vector(struct vector3 *destination, const struct vector3 *value)
{
    destination->x = value->x;
    destination->y = value->y;
    destination->z = value->z;
}

static __forceinline void initialize_primitive(struct primitive *primitive)
{
    primitive->object.methods = vtable_UPrimitive;
    copy_vector(&primitive->minimum, default_minimum);
    copy_vector(&primitive->maximum, default_maximum);
    primitive->sphere_center.x = 0.0f;
    primitive->sphere_center.y = 0.0f;
    primitive->sphere_center.z = 0.0f;
    primitive->sphere_radius = 0.0f;
}

void place_UPrimitive(struct primitive *primitive)
{
    if (primitive)
        initialize_primitive(primitive);
}

#define PLACE_PRIMITIVE(type) \
    void place_##type(struct primitive *primitive) \
    { \
        if (primitive) { \
            initialize_primitive(primitive); \
            primitive->object.methods = vtable_##type; \
        } \
    }

PLACE_PRIMITIVE(UMeshInstance)
PLACE_PRIMITIVE(ULodMeshInstance)
PLACE_PRIMITIVE(UProjectorPrimitive)
PLACE_ARRAY(UEnum, value_record, field.object, value)
PLACE_ARRAY(UConst, value_record, field.object, value)
PLACE_ARRAY(UIndexBuffer, buffer_record, object, buffer)
PLACE_ARRAY(USkinVertexBuffer, buffer_record, object, buffer)
PLACE_VERTEX_STREAM(UVertexStreamVECTOR, 12, 1)
PLACE_VERTEX_STREAM(UVertexStreamUV, 8, 3)
PLACE_VERTEX_STREAM(UVertexStreamPosNormTex, 40, 5)
PLACE_VERTEX_STREAM(UVertexBuffer, 44, 4)

PLACE_PROPERTY(UByteProperty)
PLACE_PROPERTY(UIntProperty)
PLACE_PROPERTY(UDelegateProperty)
PLACE_PROPERTY(UBoolProperty)
PLACE_PROPERTY(UFloatProperty)
PLACE_PROPERTY(UObjectProperty)
PLACE_PROPERTY(UClassProperty)
PLACE_PROPERTY(UNameProperty)
PLACE_PROPERTY(UStrProperty)
PLACE_PROPERTY(UFixedArrayProperty)
PLACE_PROPERTY(UArrayProperty)
PLACE_PROPERTY(UMapProperty)
PLACE_PROPERTY(UStructProperty)
PLACE_PARTICLE(UBeamEmitter)
PLACE_PARTICLE(UMeshEmitter)
PLACE_PARTICLE(USparkEmitter)
PLACE_PARTICLE(USpriteEmitter)
PLACE_PARTICLE(UTrailEmitter)
PLACE_PARTICLE(UFlicFlocEmitter)

/* place_UPackage */
void place_UPackage(struct package_header *package)
{
    if (package) {
        package->object.methods = vtable_UPackage;
        package->unk_30 = 0;
    }
}

/* place_UStruct */
void place_UStruct(struct struct_header *record)
{
    if (record) {
        record->field.object.methods = vtable_UStruct;
        record->unk_3c = 0;
        record->unk_40 = 0;
    }
}

/* place_UFunction */
void place_UFunction(struct struct_header *function)
{
    if (function) {
        function->unk_3c = 0;
        function->unk_40 = 0;
        function->field.object.methods = vtable_UFunction;
    }
}

/* place_UState */
void place_UState(struct state_header *state)
{
    if (state) {
        state->record.unk_3c = 0;
        state->record.unk_40 = 0;
        state->record.field.object.methods = vtable_UState;
        state->unk_80 = 0;
        state->unk_84 = 0;
    }
}

/* place_UPalette */
void place_UPalette(struct palette_header *palette)
{
    if (palette) {
        palette->object.methods = vtable_UPalette;
        palette->colors.data = 0;
        palette->colors.count = 0;
        palette->colors.capacity = 0;
        palette->unk_34 = 0;
        palette->unk_38 = 0;
    }
}

/* place_UActorChannel */
void place_UActorChannel(struct actor_channel *channel)
{
    int array;

    if (channel) {
        channel->object.methods = vtable_UActorChannel;
        for (array = 0; array < 3; ++array) {
            channel->unk_80[array].data = 0;
            channel->unk_80[array].count = 0;
            channel->unk_80[array].capacity = 0;
        }
    }
}
