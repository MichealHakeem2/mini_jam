
#pragma once

enum class SceneId {
    Start,
    Story,
    Outside,
    LivingRoom,
    Kitchen,
    PotionRoom,
    GameOver,
    Success,
    Final
};

inline const char* const ingredientNames[7] = {
    "Aloe Vera",
    "Crow Skull",
    "Cursed Eye",
    "Finger",
    "Horn",
    "Rosemary",
    "Slime"
};

struct GameState {
    bool bookOpened = false;

    bool ingredients[7] = {
        false, false, false, false, false, false, false
    };

    bool ingredientPuzzlesSolved[7] = {
        false, false, false, false, false, false, false
    };

    int hearts = 3;
    bool soundOn = true;
    int soundVolume = 70;

    SceneId current = SceneId::Start;
    SceneId lastRoom = SceneId::Outside;

    bool hasRequest = false;
    SceneId requested = SceneId::Start;

    void goTo(SceneId id) {
        requested = id;
        hasRequest = true;
    }

    bool hasAll() const {
        for (bool ingredient : ingredients) {
            if (!ingredient)
                return false;
        }

        return true;
    }
};
