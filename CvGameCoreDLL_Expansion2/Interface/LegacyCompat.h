#pragma once
#ifndef INCLUDED_LEGACY_COMPAT
#define INCLUDED_LEGACY_COMPAT

// Stand-ins for legacy macros that the gamecore still uses, so that it does not depend on the legacy headers for them,
// and the runtime specifics the gamecore needs, collected in one place. Included first by the PCH.

// FirePlace FDefNew.h. The memory pool and tag arguments are ignored, as they are by FirePlace without its memory
// tracker. Spelled exactly like FirePlace's definition: FDefNew.h still arrives through the legacy ABI headers
// (FFastVector.h -> FMemHooks.h), and an identical redefinition is allowed and silent.
#define	FNEW( type, mpool, tag ) new type

// Aligned heap memory (the VC9 runtime has no C11 aligned_alloc). Free with FREEALIGNED only.
#include <malloc.h>
#define MALLOCALIGNED(size, alignment) _aligned_malloc((size), (alignment))
#define FREEALIGNED(ptr) _aligned_free(ptr)

#endif
