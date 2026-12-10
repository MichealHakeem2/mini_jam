#pragma once

enum class SceneId { Start, Story, Outside, LivingRoom, Kitchen, PotionRoom, GameOver, Success, Final };
inline const char* const ingredientNames[4] = { "Moon Flower", "Frog Eye", "Bat Wing", "Spider Silk" };
struct GameState {
    bool bookOpened = false;
    bool ingredients[4] = { false, false, false, false };

    bool ingredientPuzzlesSolved[4] = { false, false, false, false };

    int hearts = 3;
    SceneId current = SceneId::Start;
    SceneId lastRoom = SceneId::Outside;

    bool hasRequest = false;
    SceneId requested = SceneId::Start;
    void goTo(SceneId id) { requested = id; hasRequest = true; }

    bool hasAll() const {
        for (bool b : ingredients) if (!b) return false;
        return true;
    }
};
