#include "overworld_fossil_scan.h"

/* Include via cubiomes/ so finders.h resolves next to the real terrainnoise.h
 * (not the viewer MinGW shim under cubiomes_view_inc/). */
#include "features/overworld_fossil.h"

#include <stdlib.h>

int getOverworldFossils(int mc, uint64_t seed, int x0, int z0, int x1, int z1,
        OverworldFossilPos *out, int nout, int rough)
{
    (void)rough; /* reserved: full terrain check is required for accuracy */
    if (!out || nout <= 0 || mc < MC_1_13)
        return 0;

    int cx0 = x0 >> 4;
    int cz0 = z0 >> 4;
    int cx1 = (x1 - 1) >> 4;
    int cz1 = (z1 - 1) >> 4;
    if (cx1 < cx0 || cz1 < cz0)
        return 0;

    /* TerrainNoise is huge — never put it on the stack. */
    TerrainNoise *tn = (TerrainNoise *)calloc(1, sizeof(TerrainNoise));
    if (!tn)
        return 0;
    setupTerrainNoise(tn, mc, 0);
    initTerrainNoise(tn, seed, DIM_OVERWORLD);

    StructureSaltConfig ss_coal = {0}, ss_diamond = {0};
    int have_coal = getOverworldFossilSalt(Coal_Fossil, mc, desert, &ss_coal);
    int have_diamond = getOverworldFossilSalt(Diamond_Fossil, mc, desert, &ss_diamond);

    int n = 0;
    for (int cz = cz0; cz <= cz1 && n < nout; cz++)
    {
        for (int cx = cx0; cx <= cx1 && n < nout; cx++)
        {
            const int types[2] = { Coal_Fossil, Diamond_Fossil };
            const int have[2] = { have_coal, have_diamond };
            StructureSaltConfig *ss[2] = { &ss_coal, &ss_diamond };

            for (int t = 0; t < 2 && n < nout; t++)
            {
                if (!have[t])
                    continue;

                StructureSaltConfig ssconf = *ss[t];
                if (mc < MC_1_18 && mc >= MC_1_16_1)
                {
                    int biome = getBiomeAt(&tn->g, 4, (cx * 4) + 2, 2, (cz * 4) + 2);
                    if (!getOverworldFossilSalt(types[t], mc, biome, &ssconf))
                        continue;
                }

                FossilVariant fv;
                if (!isViableOverworldFossil(cx, cz, types[t], tn, ssconf, &fv))
                    continue;

                /* Use chunk origin for area filter when Y-placement moved the
                 * reported X/Z outside the chunk (post-1.18 centering). */
                int ox = cx << 4;
                int oz = cz << 4;
                if (ox < x0 || ox >= x1 || oz < z0 || oz >= z1)
                    continue;

                out[n].x = fv.pos.x;
                out[n].y = fv.pos.y;
                out[n].z = fv.pos.z;
                out[n].type = fv.type;
                out[n].rot = fv.rot;
                out[n].fossilIndex = fv.fossilIndex;
                out[n].sx = fv.sx;
                out[n].sy = fv.sy;
                out[n].sz = fv.sz;
                out[n].numOreBlocks = fv.numOreBlocks;
                n++;
            }
        }
    }
    free(tn);
    return n;
}
