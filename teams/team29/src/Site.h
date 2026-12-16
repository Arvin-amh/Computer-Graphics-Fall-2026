#pragma once

// The whole plot: draws every structure and object from the SiteLayout, and
// registers what visitors cannot walk through.

#include "Primitives.h"
#include "SiteLayout.h"

namespace team29 {

// Geometry computed once in init(); drawing only reads it.
struct SiteMeshes {
    prim::RevolvedMesh siloShell;
};

SiteMeshes buildMeshes();
void drawSite(const SiteLayout& site, const SiteMeshes& meshes);
void addColliders(citylab::Context& ctx, const SiteLayout& site);

}  // namespace team29
