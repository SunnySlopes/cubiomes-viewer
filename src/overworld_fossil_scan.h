#ifndef OVERWORLD_FOSSIL_SCAN_H
#define OVERWORLD_FOSSIL_SCAN_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Viewer-side scan helper. Keeps real TerrainNoise out of shimmed TUs. */
typedef struct {
    int x, y, z;
    int type;         /* Coal_Fossil or Diamond_Fossil */
    int rot;
    int fossilIndex;
    int sx, sy, sz;
    int numOreBlocks;
} OverworldFossilPos;

/*
 * Scan block range [x0,z0) .. [x1,z1) for overworld fossils.
 * When rough!=0, skip expensive terrain viability (reserved; currently unused).
 * Returns number of fossils written to out (capped at nout).
 */
int getOverworldFossils(int mc, uint64_t seed, int x0, int z0, int x1, int z1,
        OverworldFossilPos *out, int nout, int rough);

#ifdef __cplusplus
}
#endif

#endif /* OVERWORLD_FOSSIL_SCAN_H */
