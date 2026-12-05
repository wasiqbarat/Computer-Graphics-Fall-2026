#pragma once

#include "StadiumLayout.h"

namespace team12 {

void drawFacilities(const StadiumLayout& layout);
void addFacilityColliders(const StadiumLayout& layout, citylab::Context& ctx);

}  // namespace team12
