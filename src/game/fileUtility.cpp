/* armcc 5.04 b82 matched TU. */
/* fileUtility.cpp: makes the requests to read a file (include/grezzo/class_00639d78.h). The game's location strings
 * name the file (os\fileUtility.cpp). Written from the game's code: no zeldaret counterpart. */
#include "grezzo/class_00639d78.h"
#include "source_locations.h"
#include <new>

extern "C" {

Unk63A094* FUN_0014fa40(const wchar_t* path) {
    Unk63A094* request = new (FUN_001df978(D_0072F7F0, sizeof(Unk63A094), LOC_fileUtility_cpp_207)) Unk63A094();

    FUN_0010052c(request, path);
    request->SetUnk1B(0);
    return request;
}

Unk63A094* FUN_0020a9dc(const char* path) {
    Unk63A094* request = new (FUN_001df978(D_0072F7F0, sizeof(Unk63A094), LOC_fileUtility_cpp_219)) Unk63A094();

    FUN_00192c18(D_0072F7F0, request, path);
    FUN_003028f8(request, path);
    request->SetUnk1B(0);
    return request;
}

Unk63A094* FUN_0014fa88(const wchar_t* path, void* data, u32 size) {
    Unk63A094* request = FUN_0014fa40(path);

    FUN_00178690(request, data, size);
    return request;
}

Unk63A094* FUN_0012b24c(const char* path, void* data, u32 size) {
    Unk63A094* request = FUN_0020a9dc(path);

    FUN_00178690(request, data, size);
    return request;
}
}
