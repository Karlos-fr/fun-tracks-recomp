/*
 * Frozen reviewed declaration cohort for exact MSVC 4.2 target builds.
 * Extra unrelated extern declarations change MSVC 4.2 code generation.
 */
#ifndef FUNTRACKS_ABSOLUTE_SYMBOLS_H
#define FUNTRACKS_ABSOLUTE_SYMBOLS_H

#include "base_types.h"

/*
 * These are declarations for relocation-aware historical probes.
 * Their original addresses remain in the factorized evidence store; a normal
 * hosted build should not link this header without an alias/link script.
 */

extern const double g_FtCarVerticalTransitionMargin; /* 0x00479BA8, proven */
extern const double g_FtSimulationStepOneOver72; /* 0x00479BB0, proven */
extern const double g_FtCarMeshScaleX; /* 0x00479D60, proven */
extern const double g_FtCarMeshScaleY; /* 0x00479D68, proven */
extern const double g_FtCarMeshScaleZ; /* 0x00479D70, proven */
extern const double g_FtCarDirectionSpeedScale; /* 0x0047AC68, proven */
extern const double g_FtCarDirectionAngleMinimum; /* 0x0047AC70, proven */
extern const double g_FtCarDirectionAngleMaximum; /* 0x0047AC78, proven */
extern const double g_FtCarDirectionAngleWrappedMinimum; /* 0x0047AC80, proven */
extern const double g_FtRadiansZero; /* 0x0047AD98, proven */
extern const double g_FtRadiansFullTurn; /* 0x0047ADA0, proven */
extern const double g_FtRadiansZeroByOffset47ADA8; /* 0x0047ADA8, proven */
extern FtAddress32 g_FtRegionNodeChainHead; /* 0x0047C030, proven */
extern int32_t g_FtHighResolutionTimerAvailable; /* 0x00493700, proven */
extern int32_t g_FtApplicationLifecyclePhase; /* 0x00493714, proven */
extern int32_t g_FtApplicationClockMilliseconds; /* 0x0049371C, proven */
extern int32_t g_FtApplicationInitializationDispatched; /* 0x00493790, proven */
extern int32_t g_FtApplicationShutdownCompleted; /* 0x00493794, proven */
extern FtAddress32 g_FtRenderWorldRecordPoolBase; /* 0x00498710, proven */
extern FtAddress32 g_FtRenderLevelShadowData; /* 0x0049871C, proven */
extern char g_FtCannotUseGraphicsModeMessage[31]; /* 0x004989D4, proven */
extern const char g_FtOutOfMemoryMessage; /* 0x004997A8, proven */
extern int32_t g_FtWorldState49C9A4; /* 0x0049C9A4, proven_role_not_named */
extern int32_t g_FtWorldState49C9B4; /* 0x0049C9B4, proven_role_not_named */
extern const char g_FtBinaryWriteMode; /* 0x0049C9BC, proven */
extern int32_t g_FtSoftwareRasterizerScratchInitialized; /* 0x004B3CDC, proven */
extern int32_t g_FtDirectInputTimerModeEnabled; /* 0x004BA654, proven */
extern uint8_t g_FtKeyboardCodeToText[84]; /* 0x004BA658, proven */
extern int32_t g_FtGraphicsWidth; /* 0x004BA6D8, proven */
extern int32_t g_FtGraphicsHeight; /* 0x004BA6DC, proven */
extern int32_t g_FtGraphicsColorDepth; /* 0x004BA6E0, proven */
extern int32_t g_FtGraphicsOptionByOffset4BA6E4; /* 0x004BA6E4, proven_role_not_named */
extern FtAddress32 g_FtHeaderCompatByOffset004BA6F0; /* 0x004BA6F0, proven */
extern const char g_FtReadMode; /* 0x004BA78C, proven */
extern int32_t g_FtSoundSystemState; /* 0x004BA79C, proven */
extern char g_FtDefaultDebugLogFileName[256]; /* 0x004BAB80, proven */
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
extern FtDebugLogSwitches g_FtDebugLogSwitches;
extern int32_t g_FtRendererScratchInitializedByOffset4BACDC; /* 0x004BACDC, proven_role_not_named */
extern int32_t g_FtRendererScratchInitializedByOffset4BACE0; /* 0x004BACE0, proven_role_not_named */
extern char g_FtDefaultRendererResourceName; /* 0x004BACF0, proven */
extern uint8_t g_FtRasterizerLookupCarryByOffset4BAD58; /* 0x004BAD58, proven_role_not_named */
extern uint32_t g_FtRasterizerLookupStepByOffset4BAD5C; /* 0x004BAD5C, proven_role_not_named */
extern FtAddress32 g_FtRasterizerLookupSourceByOffset4BAD60; /* 0x004BAD60, proven_role_not_named */
extern FtAddress32 g_FtRasterizerLookupTableByOffset4BAD64; /* 0x004BAD64, proven_role_not_named */
extern uint8_t g_FtRasterizerSampleCarryByOffset4BAEF4; /* 0x004BAEF4, proven_role_not_named */
extern uint32_t g_FtRasterizerSampleStepByOffset4BAEF8; /* 0x004BAEF8, proven_role_not_named */
extern FtAddress32 g_FtRasterizerSampleSourceByOffset4BAEFC; /* 0x004BAEFC, proven_role_not_named */
extern FtAddress32 g_FtNamedRecordListHead; /* 0x004BAF0C, proven */
extern FtAddress32 g_FtRegionNodeChainInsertionCursor; /* 0x004BCD4C, proven */
extern FtAddress32 g_FtBufferByOffset4BCD50; /* 0x004BCD50, proven_role_not_named */
extern int32_t g_FtCurrentRegionRemapMode; /* 0x004BCD58, proven */
extern int32_t g_FtSoundQueueEnabledByOffset4BE874; /* 0x004BE874, proven_role_not_named */
extern double g_FtInputRateBField4BE8A0; /* 0x004BE8A0, proven_role_not_named */
extern double g_FtInputRateAField4BE8C0; /* 0x004BE8C0, proven_role_not_named */
extern int32_t g_FtMaxDoubledChunkSizeByOffset4C4C54; /* 0x004C4C54, proven_role_not_named */
extern int32_t g_FtInputCounterByOffset4C4E5C; /* 0x004C4E5C, proven_role_not_named */
extern FtAddress32 g_FtInputStateByteTableBase; /* 0x004C50E0, proven */
extern int32_t g_FtSoundQueueEnabledByOffset4C50F4; /* 0x004C50F4, proven_role_not_named */
extern int32_t g_FtApplicationSubsystemsInitialized; /* 0x004C5390, proven */
extern FtAddress32 g_FtMainWindow; /* 0x004C539C, proven */
extern int32_t g_FtRasterizerFlagByOffset50DD6C; /* 0x0050DD6C, proven_role_not_named */
extern FtAddress32 g_FtKeyboardTextRingCursor; /* 0x0050DE10, proven */
extern FtCodePtr32 g_FtKeyboardEventHookByOffset50DE14; /* 0x0050DE14, proven_role_not_named */
extern uint8_t g_FtKeyboardTextRing[32]; /* 0x0050DE18, proven */
extern uint8_t g_FtKeyboardTextRingWrap; /* 0x0050DE38, proven */
extern uint8_t g_FtKeyboardKeyStates[256]; /* 0x0050DE60, proven */
extern uint32_t g_FtDirectInputValueByOffset50DF64; /* 0x0050DF64, proven_role_not_named */
extern uint32_t g_FtDirectInputValueByOffset50E274; /* 0x0050E274, proven_role_not_named */
extern FtCodePtr32 g_FtInputPollHookByOffset50E678; /* 0x0050E678, proven_role_not_named */
extern FtAddress32 g_FtDirectInputTimerContextByOffset50E67C; /* 0x0050E67C, proven_role_not_named */
extern FtCodePtr32 g_FtGraphicsBackendSlot00ByOffset; /* 0x0050EB68, proven */
extern FtCodePtr32 g_FtGraphicsBackendInitialize; /* 0x0050EB6C, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot08ByOffset; /* 0x0050EB70, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot0CByOffset; /* 0x0050EB74, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot10ByOffset; /* 0x0050EB78, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot14ByOffset; /* 0x0050EB7C, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot18ByOffset; /* 0x0050EB80, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot1CByOffset; /* 0x0050EB84, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot20ByOffset; /* 0x0050EB88, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot24ByOffset; /* 0x0050EB8C, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot28ByOffset; /* 0x0050EB90, proven */
extern FtCodePtr32 g_FtGraphicsBackendSlot2CByOffset; /* 0x0050EB94, proven */
extern FtCodePtr32 g_FtGraphicsBackendPaletteOrUpload; /* 0x0050EB98, proven */
extern FtCodePtr32 g_FtGraphicsBackendRestoreSurfaces; /* 0x0050EB9C, proven */
extern FtCodePtr32 g_FtSoftwareRendererPostInitialize; /* 0x0050EBA0, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot04ByOffset; /* 0x0050EBA4, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot08ByOffset; /* 0x0050EBA8, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot0CByOffset; /* 0x0050EBAC, proven */
extern FtCodePtr32 g_FtSoftwareRendererConfigureTarget; /* 0x0050EBB0, proven */
extern FtCodePtr32 g_FtSoftwareRendererSetViewport; /* 0x0050EBB4, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot18ByOffset; /* 0x0050EBB8, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot1CByOffset; /* 0x0050EBBC, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot20ByOffset; /* 0x0050EBC0, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot24ByOffset; /* 0x0050EBC4, read_proven_writer_unresolved */
extern FtCodePtr32 g_FtSoftwareRendererSlot28ByOffset; /* 0x0050EBC8, read_proven_writer_unresolved */
extern FtCodePtr32 g_FtSoftwareRendererSlot2CByOffset; /* 0x0050EBCC, read_proven_writer_unresolved */
extern FtCodePtr32 g_FtSoftwareRendererSlot30ByOffset; /* 0x0050EBD0, read_proven_writer_unresolved */
extern FtCodePtr32 g_FtSoftwareRendererSlot34ByOffset; /* 0x0050EBD4, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot38ByOffset; /* 0x0050EBD8, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot3CByOffset; /* 0x0050EBDC, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot40ByOffset; /* 0x0050EBE0, proven */
extern FtCodePtr32 g_FtSoftwareRendererSlot44ByOffset; /* 0x0050EBE4, proven */
extern FtCodePtr32 g_FtSoftwareRendererApplyConfig; /* 0x0050EBE8, proven */
extern FtCodePtr32 g_FtSoftwareRendererGetConfig; /* 0x0050EBEC, proven */
extern uint32_t g_FtHeaderCompatByOffset0050EBF0; /* 0x0050EBF0, proven */
extern int32_t g_FtHeaderCompatByOffset0050EBF4; /* 0x0050EBF4, proven */
extern uint32_t g_FtHeaderCompatByOffset0050EBF8; /* 0x0050EBF8, proven */
extern uint32_t g_FtHeaderCompatByOffset0050EC00; /* 0x0050EC00, proven */
extern uint32_t g_FtHeaderCompatByOffset0050EC04; /* 0x0050EC04, proven */
extern int32_t g_FtHeaderCompatByOffset0050ED20; /* 0x0050ED20, proven */
extern int32_t g_FtHeaderCompatByOffset0050ED24; /* 0x0050ED24, proven */
extern int32_t g_FtHeaderCompatByOffset0050ED28; /* 0x0050ED28, proven */
extern uint32_t g_FtHeaderCompatByOffset0050ED2C; /* 0x0050ED2C, proven */
extern int32_t g_FtHeaderCompatByOffset0050ED30; /* 0x0050ED30, proven */
extern uint32_t g_FtHeaderCompatByOffset0050ED34; /* 0x0050ED34, proven */
extern uint32_t g_FtHeaderCompatByOffset0050ED38; /* 0x0050ED38, proven */
extern int32_t g_FtSoundDisabled; /* 0x0050ED40, proven */
extern FtAddress32 g_FtSoundResourceBankTableAnchor[8]; /* 0x0050F528, proven */
extern FtAddress32 g_FtSoftwareRendererResourceFreeSlotTableAnchor[2000]; /* 0x00512C58, proven */
extern uint32_t g_FtSoftwareRendererResourceDescriptorScratchAnchor[16]; /* 0x00514B98, proven */
extern uint32_t g_FtSoftwareRendererResourceHandlePoolAnchor[6000]; /* 0x00514BD8, proven */
extern FtAddress32 g_FtSoftwareRendererResourceFreeSlotCursor; /* 0x0051A998, proven */
extern int32_t g_FtRendererScratchStateByOffset51A9CC; /* 0x0051A9CC, proven_role_not_named */
extern FtAddress32 g_FtRendererScratchBufferByOffset51A9D8; /* 0x0051A9D8, proven_role_not_named */
extern FtAddress32 g_FtRendererScratchBufferByOffset51A9DC; /* 0x0051A9DC, proven_role_not_named */
extern FtAddress32 g_FtRendererScratchBufferByOffset51A9E0; /* 0x0051A9E0, proven_role_not_named */
extern int32_t g_FtRendererScratchStateByOffset51AA50; /* 0x0051AA50, proven_role_not_named */
extern FtAddress32 g_FtRendererScratchBufferByOffset51AA5C; /* 0x0051AA5C, proven_role_not_named */
extern FtAddress32 g_FtRendererScratchBufferByOffset51AA60; /* 0x0051AA60, proven_role_not_named */
extern FtAddress32 g_FtRendererScratchBufferByOffset51AA64; /* 0x0051AA64, proven_role_not_named */
extern uint8_t g_FtDefaultResourceRecord[77]; /* 0x0051AAE0, proven */
extern int32_t g_FtLookupTableByOffset51BB60; /* 0x0051BB60, proven */
extern uint32_t g_FtDefaultResourceLookupField00; /* 0x0051FBC8, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField04; /* 0x0051FBCC, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField08; /* 0x0051FBD0, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField0C; /* 0x0051FBD4, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField10; /* 0x0051FBD8, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField14; /* 0x0051FBDC, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField18; /* 0x0051FBE0, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField1C; /* 0x0051FBE4, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField20; /* 0x0051FBE8, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField24; /* 0x0051FBEC, proven_role_not_named */
extern uint32_t g_FtDefaultResourceLookupField28; /* 0x0051FBF0, proven_role_not_named */
extern uint32_t g_FtRendererStateByOffset51FC20[4]; /* 0x0051FC20, proven_role_not_named */
extern FtAddress32 g_Ft3dsChunkCursor; /* 0x0051FCD4, proven */
extern FtAddress32 g_FtRendererRegistryHeadByOffset51FE40; /* 0x0051FE40, proven */
extern uint32_t g_FtRendererRegistryLookupByOffset51FF58; /* 0x0051FF58, proven_role_not_named */
extern FtAddress32 g_FtSoundMixerWorkspaceAllocation; /* 0x005203E4, proven */
extern FtAddress32 g_FtSoundMixerAuxiliaryAllocation; /* 0x0052040C, proven_role_not_named */
extern FtAddress32 g_FtResourceChunkCursor; /* 0x0052560C, proven */
extern int32_t g_FtGameStateByOffset525E5C; /* 0x00525E5C, proven_role_not_named */
extern FtAddress32 g_FtLevelColorFileBuffer; /* 0x0054F900, proven */
extern int32_t g_FtInitializationStatusByOffset54F970; /* 0x0054F970, proven_role_not_named */
extern uint8_t g_FtOpaqueZeroFillRegion_0054F9F0[13200];
extern char g_FtTrackRegionName[128];
extern FtAddress32 g_FtRaceParticipantBase; /* 0x00552FFC, proven */
extern uint32_t g_FtFrameWidth; /* 0x00553000, proven */
extern int32_t g_FtGameStateByOffset553290; /* 0x00553290, proven_role_not_named */
extern FtAddress32 g_FtLevelShadowData; /* 0x00563BE4, proven */
extern int32_t g_FtGameStateByOffset563BF4; /* 0x00563BF4, proven_role_not_named */
extern uint32_t g_FtFrameHeight; /* 0x00563C10, proven */
extern int32_t g_FtGameStateByOffset563C3C; /* 0x00563C3C, proven_role_not_named */
extern FtAddress32 g_FtCarMotionBase; /* 0x00563D54, proven */
extern int32_t g_FtGameStateByOffset563DA4; /* 0x00563DA4, proven_role_not_named */
extern FtAddress32 g_FtFrameBuffer; /* 0x00563DB0, proven */
extern FtAddress32 g_FtCarStateBase; /* 0x00563DC0, proven */
extern FtAddress32 g_FtCarMeshAssetTableAnchor; /* 0x00563DD0, proven */
extern FtAddress32 g_FtCarWorldObjectBase; /* 0x00563DFC, proven */
extern char g_FtGraphicsErrorBufferAnchor[256]; /* 0x0058C3C0, proven_role_not_named */
extern uint32_t g_FtCarMeshBufferAnchor[22000]; /* 0x0058C8B0, proven */
extern int32_t g_FtGameLifecycleState; /* 0x005C2164, proven */
extern FtAddress32 g_FtWorkAllocationByOffset5C2DE8; /* 0x005C2DE8, proven_role_not_named */
extern FtAddress32 g_FtWorkAllocationByOffset5C2DEC; /* 0x005C2DEC, proven_role_not_named */
extern FtAddress32 g_FtWorkAllocationByOffset5C2DF4; /* 0x005C2DF4, proven_role_not_named */
extern FtAddress32 g_FtWorkAllocationByOffset5C2F14; /* 0x005C2F14, proven_role_not_named */
extern FtAddress32 g_FtWorkAllocationByOffset5C2F18; /* 0x005C2F18, proven_role_not_named */
extern int32_t g_FtScriptPlayerMemoryArenaIndex; /* 0x005C30D0, proven */
extern FtAddress32 g_FtSoftwareRasterizerScratchBufferByOffset5C42E8; /* 0x005C42E8, proven_role_not_named */
extern FtAddress32 g_FtSoftwareRasterizerScratchBufferByOffset5C42EC; /* 0x005C42EC, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F0; /* 0x005C42F0, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F4; /* 0x005C42F4, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F8; /* 0x005C42F8, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42FC; /* 0x005C42FC, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4310; /* 0x005C4310, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4314; /* 0x005C4314, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4318; /* 0x005C4318, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C431C; /* 0x005C431C, proven_role_not_named */
extern FtAddress32 g_FtRenderDataByOffset5C43C0; /* 0x005C43C0, proven_role_not_named */
extern int32_t g_FtWorldMemoryPoolDescriptorCount; /* 0x005C5380, proven */
extern FtAddress32 g_FtRenderDataByOffset5C5384; /* 0x005C5384, proven_role_not_named */
extern FtAddress32 g_FtWorldRecordPoolBase; /* 0x005C538C, proven */
extern FtAddress32 g_FtWorldOwnedAllocationTable; /* 0x005C53A0, proven */
extern int32_t g_FtWorldOwnedAllocationCount; /* 0x005C53A4, proven */
extern FtAddress32 g_FtDebugLogStream; /* 0x005C5458, proven */
extern FtAddress32 g_FtMemoryArenaTable[256]; /* 0x005C5470, proven */
extern uint32_t g_FtHeaderCompatByOffset005C807C; /* 0x005C807C, proven_role_not_named */
extern uint32_t g_FtHeaderCompatByOffset005C8080; /* 0x005C8080, proven_role_not_named */
extern int32_t g_FtHeaderCompatByOffset005C8084; /* 0x005C8084, proven_role_not_named */
extern int32_t g_FtHeaderCompatByOffset005C8088; /* 0x005C8088, proven_role_not_named */
extern int32_t g_FtHeaderCompatByOffset005C808C; /* 0x005C808C, proven_role_not_named */
extern int32_t g_FtHeaderCompatByOffset005C8090; /* 0x005C8090, proven_role_not_named */
extern uint32_t g_FtHeaderCompatByOffset005C8094; /* 0x005C8094, proven_role_not_named */
extern uint32_t g_FtHeaderCompatByOffset005C8098; /* 0x005C8098, proven_role_not_named */
extern uint32_t g_FtHeaderCompatByOffset005C809C; /* 0x005C809C, proven_role_not_named */
extern uint32_t g_FtHeaderCompatByOffset005C80A0; /* 0x005C80A0, proven_role_not_named */
extern FtAddress32 g_FtHeaderCompatByOffset005C80A4; /* 0x005C80A4, proven_role_not_named */
extern FtCodePtr32 g_FtImportPostMessageA; /* 0x005D53DC, proven */
extern FtCodePtr32 g_FtImportMciSendStringA; /* 0x005D5468, proven */
extern FtCodePtr32 g_FtImportTimeEndPeriod; /* 0x005D5478, proven */

#endif /* FUNTRACKS_ABSOLUTE_SYMBOLS_H */
