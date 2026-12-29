/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_bgcheck.c. CollisionHeader_GetVirtual. CollisionHeader_SegmentedToVirtual is static: MM3D inlines it.
 * Each Lib_SegmentedToVirtual is the game's mov r0, r0 (the linker inlines that one-instruction function).
 * The pointer fields sit 8 bytes later than mm's for vtxList and polyList. */
#include "global.h"

extern "C" {

static void CollisionHeader_SegmentedToVirtual(CollisionHeader* colHeader) {
    colHeader->vtxList = (Vec3s*)Lib_SegmentedToVirtual(colHeader->vtxList);
    colHeader->polyList = (CollisionPoly*)Lib_SegmentedToVirtual(colHeader->polyList);
    if (colHeader->surfaceTypeList != NULL) {
        colHeader->surfaceTypeList = (SurfaceType*)Lib_SegmentedToVirtual(colHeader->surfaceTypeList);
    }
    if (colHeader->bgCamList != NULL) {
        colHeader->bgCamList = (BgCamInfo*)Lib_SegmentedToVirtual(colHeader->bgCamList);
    }
    if (colHeader->waterBoxes != NULL) {
        colHeader->waterBoxes = (WaterBox*)Lib_SegmentedToVirtual(colHeader->waterBoxes);
    }
}

void CollisionHeader_GetVirtual(void* colHeader, CollisionHeader** dest) {
    *dest = (CollisionHeader*)Lib_SegmentedToVirtual(colHeader);
    CollisionHeader_SegmentedToVirtual(*dest);
}
}
