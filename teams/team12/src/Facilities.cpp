#include "Facilities.h"

#include "Geometry.h"

namespace team12 {
namespace {

constexpr glm::vec3 glass{0.16f, 0.36f, 0.43f};
constexpr glm::vec3 darkGlass{0.08f, 0.13f, 0.16f};
constexpr glm::vec3 doorRed{0.54f, 0.035f, 0.07f};

// A closed, hand-made saw-tooth canopy. Each tooth is a triangular prism;
// the three teeth make the commercial roofs readable from the gate.
void drawSawToothCanopy(float width, float depth, float y, glm::vec3 color) {
    Mesh canopy;
    constexpr int teeth = 3;
    const float toothWidth = width / teeth;
    for (int tooth = 0; tooth < teeth; ++tooth) {
        const float left = -width * 0.5f + tooth * toothWidth;
        const float right = left + toothWidth;
        const float front = depth * 0.5f;
        const float back = -depth * 0.5f;
        const float ridge = (front + back) * 0.5f;
        const glm::vec3 a{left, y, front}, b{right, y, front};
        const glm::vec3 c{right, y, back}, d{left, y, back};
        const glm::vec3 e{left, y + 0.55f, ridge}, f{right, y + 0.55f, ridge};
        addQuad(canopy, a, b, f, e);
        addQuad(canopy, d, e, f, c);
        addQuad(canopy, a, d, c, b);
        addTriangle(canopy, a, e, d);
        addTriangle(canopy, b, c, f);
    }
    drawMesh(canopy, color);
}

void drawFrontDoor(float front, float width, float height, float openingDegrees) {
    // OpenGL post-multiplies: T(p) * R * T(-p) rotates about the left hinge.
    const glm::vec3 hinge{-width * 0.5f, 0.0f, front + 0.055f};
    const ScopedMatrix doorFrame;
    glTranslatef(hinge.x, hinge.y, hinge.z);  // T(p)
    glRotatef(openingDegrees, 0.0f, 1.0f, 0.0f);  // R
    glTranslatef(-hinge.x, -hinge.y, -hinge.z);  // T(-p)
    drawBox({0.0f, height * 0.5f, front + 0.055f}, {width, height, 0.10f}, doorRed);
    drawBox({width * 0.32f, height * 0.52f, front + 0.115f}, {0.05f, 0.08f, 0.04f}, palette::steel);
}

void drawWindow(float x, float y, float front, float width, float height) {
    drawBox({x, y, front + 0.045f}, {width, height, 0.07f}, glass);
    drawBox({x, y, front + 0.085f}, {width + 0.16f, height + 0.16f, 0.05f}, palette::steel);
}

// Coordinates are local to a building. Moving a facility frame moves every part.
void drawPublicBuilding(glm::vec2 size, float wallHeight, glm::vec3 wallColor,
                        float doorAngle, bool sawToothRoof, bool fanShop) {
    const float front = size.y * 0.5f;
    const float side = size.x * 0.5f;
    constexpr float doorWidth = 2.05f;
    drawBox({0.0f, 0.10f, 0.0f}, {size.x + 0.45f, 0.20f, size.y + 0.45f}, palette::concrete);
    drawBox({0.0f, wallHeight * 0.5f, 0.0f}, {size.x, wallHeight, size.y}, wallColor);
    drawBox({0.0f, wallHeight + 0.14f, 0.0f}, {size.x + 0.40f, 0.28f, size.y + 0.40f}, palette::steel);
    drawBox({0.0f, 1.25f, front + 0.025f}, {doorWidth + 0.42f, 2.70f, 0.13f}, palette::facadeWhite);
    drawFrontDoor(front, doorWidth, 2.35f, doorAngle);
    drawWindow(-side * 0.54f, wallHeight * 0.57f, front, size.x * 0.21f, wallHeight * 0.34f);
    drawWindow( side * 0.54f, wallHeight * 0.57f, front, size.x * 0.21f, wallHeight * 0.34f);
    drawWindow(-side * 0.63f, wallHeight * 0.56f, -front, size.x * 0.17f, wallHeight * 0.31f);
    drawWindow( side * 0.63f, wallHeight * 0.56f, -front, size.x * 0.17f, wallHeight * 0.31f);
    drawBox({0.0f, 3.02f, front + 0.88f}, {doorWidth + 1.20f, 0.16f, 1.65f}, palette::steel);
    drawBox({0.0f, 3.34f, front + 0.92f}, {doorWidth + 0.95f, 0.34f, 0.11f}, fanShop ? palette::facadeRed : palette::facadeWhite);
    if (sawToothRoof) {
        drawSawToothCanopy(size.x * 0.84f, size.y * 0.68f, wallHeight + 0.30f, palette::facadeRed);
    } else {
        drawBox({0.0f, wallHeight + 0.32f, 0.0f}, {size.x * 0.72f, 0.35f, size.y * 0.70f}, palette::facadeWhite);
        drawBox({0.0f, wallHeight + 0.60f, 0.0f}, {size.x * 0.28f, 0.22f, size.y * 0.26f}, palette::steel);
    }
}

void drawPlayerFacility(const StadiumLayout& layout) {
    const ScopedMatrix building;
    glTranslatef(layout.playerFacilities.center.x, 0.02f, layout.playerFacilities.center.y);
    drawPublicBuilding(layout.playerFacilities.size, 4.25f, {0.57f, 0.58f, 0.59f}, -28.0f, false, false);
    const float side = layout.playerFacilities.size.x * 0.5f;
    drawBox({-side - 0.84f, 1.42f, -2.2f}, {1.45f, 2.84f, 7.20f}, palette::steel);
    drawBox({-side - 0.84f, 2.93f, -2.2f}, {1.75f, 0.20f, 7.55f}, palette::facadeWhite);
    drawBox({-side - 1.62f, 0.18f, -2.2f}, {0.22f, 0.36f, 7.70f}, palette::concrete);
}

void drawTicketOffice(const StadiumLayout& layout) {
    const ScopedMatrix building;
    glTranslatef(layout.ticketOffice.center.x, 0.02f, layout.ticketOffice.center.y);
    drawPublicBuilding(layout.ticketOffice.size, 3.65f, {0.66f, 0.66f, 0.64f}, 22.0f, true, false);
    const float front = layout.ticketOffice.size.y * 0.5f;
    for (const float x : {-4.2f, 4.2f}) {
        drawBox({x, 1.34f, front + 0.11f}, {2.75f, 1.20f, 0.16f}, darkGlass);
        drawBox({x, 0.63f, front + 0.34f}, {3.15f, 0.13f, 0.56f}, palette::steel);
    }
}

void drawFanShop(const StadiumLayout& layout) {
    const ScopedMatrix building;
    glTranslatef(layout.fanShop.center.x, 0.02f, layout.fanShop.center.y);
    drawPublicBuilding(layout.fanShop.size, 4.05f, {0.62f, 0.62f, 0.61f}, -18.0f, true, true);
    const float side = layout.fanShop.size.x * 0.5f;
    const float front = layout.fanShop.size.y * 0.5f;
    drawBox({-side + 1.20f, 2.24f, front + 0.10f}, {0.18f, 3.05f, 0.18f}, palette::steel);
    drawBox({ side - 1.20f, 2.24f, front + 0.10f}, {0.18f, 3.05f, 0.18f}, palette::steel);
    drawBox({0.0f, 3.72f, front + 0.12f}, {7.2f, 0.32f, 0.13f}, palette::facadeRed);
}

}  // namespace

void addFacilityColliders(const StadiumLayout& layout, citylab::Context& ctx) {
    const auto addBuilding = [&ctx](const Footprint& footprint, float height) {
        const glm::vec2 half = footprint.size * 0.5f;
        ctx.addCollider({footprint.center.x - half.x, 0.0f, footprint.center.y - half.y},
                        {footprint.center.x + half.x, height, footprint.center.y + half.y});
    };
    addBuilding(layout.playerFacilities, 4.6f);
    addBuilding(layout.ticketOffice, 4.3f);
    addBuilding(layout.fanShop, 4.7f);
}

void drawFacilities(const StadiumLayout& layout) {
    drawPlayerFacility(layout);
    drawTicketOffice(layout);
    drawFanShop(layout);
}

}  // namespace team12
