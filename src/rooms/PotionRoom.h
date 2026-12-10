#pragma once

#include <array>
#include <memory>
#include <vector>
#include <SFML/Audio.hpp>
#include "../scenes/Room.h"
#include "../../Match3Puzzle.h"
#include "../../Witch.h"

class PotionRoom : public Room {
public:
    PotionRoom(GameState& s, const Font& f);

protected:
    bool onInteract() override;
    void onPuzzleSolved() override;
    string prompt() const override;
    void updateWorld(float dt) override;
    void drawWorld(RenderWindow& w) override;
    std::string extraHudInfo() const override;

private:
    RectangleShape cauldron;
    Witch witch;

    sf::SoundBuffer witchSoundBuffer;
    std::unique_ptr<sf::Sound> witchSound;

    bool witchWasAlert = false;

    // Hold-E brewing
    std::array<bool, 7> placed{};
    bool brewing = false;
    float brewProgress = 0.f;
    bool needRelease = false;
    const float brewTime = 3.f;

    // Match-3 puzzle
    std::unique_ptr<Match3Puzzle> match3;
    sf::RenderWindow* windowPtr = nullptr;

    // ===== Finale: player jumps into the potion =====
    enum class EndPhase { None, Jumping, Splash };
    EndPhase endPhase = EndPhase::None;

    sf::Vector2f savedPlayerPos{ 0.f, 0.f };   // where the player stood before the puzzle
    sf::Vector2f jumpStart{ 0.f, 0.f };
    sf::Vector2f jumpEnd{ 0.f, 0.f };
    float jumpT = 0.f;                         // 0..1
    float splashT = 0.f;                       // counts down

    const float jumpDuration = 0.9f;
    const float jumpHeight = 140.f;
    const float splashTime = 1.2f;

    // Player is parked here (far off-screen) to hide it during the puzzle
    const sf::Vector2f hiddenPos{ -3000.f, -3000.f };

    // Vent
    sf::FloatRect ventRect{
        { 105.f, 55.f },
        { 190.f, 215.f }
    };

    RectangleShape ventShape;
    sf::Texture ventTex;
    sf::Shader outlineShader;
    bool ventOutlineOk = false;
    float ventGlow = 0.f;

    // Spawn
    sf::Vector2f shelfSpawn{ 220.f, 195.f };
    sf::Vector2f lastPlayerPos{ 0.f, 0.f };
    bool hasLastPos = false;

    // ===== Barrel =====
    // Invisible rectangle used ONLY by the witch's vision (computed in the constructor).
    sf::FloatRect barrelVisionBlocker;
    sf::Texture barrelOutlineTex;          // copy of barrel.png with transparent padding
    sf::Vector2f barrelOutlinePos{ 0.f, 0.f };
    float barrelScale = 1.f;
    float barrelOutlinePad = 12.f;         // padding in texture pixels
    bool barrelOutlineOk = false;

    // Room obstacles + vision-only barrel blocker.
    std::vector<sf::FloatRect> visionSolids;

    int placedCount() const;
    int nextIngredient() const;
};