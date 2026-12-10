#include "PotionRoom.h"
#include "../puzzle/TarotPuzzle.h"

// Left box is at x = 340 with width 75 -> its right edge is 415.
// Witch is 50 wide (origin at center), so she stops at 415 + 25 = 440.
PotionRoom::PotionRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Potion room", sf::Color(65, 35, 90),
        sf::Color(95, 60, 125)),
    witch({ 960.f, 560.f }, 440.f, 1180.f, false)
{
    addDoor(18.f, 415.f, 75.f, 185.f, SceneId::Kitchen, "Kitchen");

    addBox(340.f, 525.f, 75.f, 75.f);
    addBox(760.f, 525.f, 75.f, 75.f);

    cauldron.setSize({ 120.f, 100.f });
    cauldron.setPosition({ 560.f, 500.f });
    cauldron.setFillColor(sf::Color(50, 130, 90));
    cauldron.setOutlineThickness(2.f);
    cauldron.setOutlineColor(sf::Color(170, 235, 195));
}

// How many ingredients are already in the cauldron
int PotionRoom::placedCount() const {
    int count = 0;
    for (bool b : placed) {
        if (b) count++;
    }
    return count;
}

// Index of the next collected ingredient that hasn't been added yet, or -1
int PotionRoom::nextIngredient() const {
    for (int i = 0; i < 4; ++i) {
        if (state.ingredients[i] && !placed[i]) return i;
    }
    return -1;
}

bool PotionRoom::onInteract() {
    if (!near(cauldron)) return false;

    // Wait for the current ingredient to finish brewing
    if (brewing) return true;

    // All 4 brewed -> start the ritual puzzle
    if (placedCount() == 4) {
        puzzle = std::make_unique<TarotPuzzle>(font);
        activeSpot = -1;
        activeDoor = -1;
        frozen = true;
        return true;
    }

    // Add the next ingredient and start its timer
    int next = nextIngredient();
    if (next != -1) {
        placed[next] = true;
        brewing = true;
        brewTimer = brewTime;
    }

    return true;
}

void PotionRoom::onPuzzleSolved() {
    ritualWaiting = true;
}

std::string PotionRoom::prompt() const {
    if (near(cauldron)) {
        int count = placedCount();

        if (brewing)
            return "Brewing... (" + std::to_string(count) + "/4)";

        if (count == 4)
            return "Press E to cast the witch's prophecy";

        if (nextIngredient() != -1)
            return "Press E to add an ingredient (" + std::to_string(count) + "/4)";

        return "Find more ingredients (" + std::to_string(count) + "/4 added)";
    }
    return Room::prompt();
}

std::string PotionRoom::extraHudInfo() const {
    int sec = static_cast<int>(witch.secondsLeft()) + 1;
    if (witch.isAsleep())
        return "Witch: ASLEEP (" + std::to_string(sec) + "s)";
    return "Witch: AWAKE! (" + std::to_string(sec) + "s)";
}

void PotionRoom::updateWorld(float dt) {
    if (ritualWaiting) {
        if (puzzle) return;

        ritualWaiting = false;
        ritualPending = true;
        ritualTimer = 2.0f;
    }

    if (ritualPending) {
        ritualTimer -= dt;
        if (ritualTimer <= 0.f) state.goTo(SceneId::Success);
        return;
    }

    if (frozen) return;

    // Brewing timer for the current ingredient
    if (brewing) {
        brewTimer -= dt;
        if (brewTimer <= 0.f) {
            brewTimer = 0.f;
            brewing = false;
        }
    }

    witch.update(dt, player.getBounds(), player.isStealth(), solids);
    if (witch.caughtPlayer()) {
        state.goTo(SceneId::GameOver);
    }
}

void PotionRoom::drawWorld(sf::RenderWindow& w) {
    w.draw(cauldron);

    sf::Vector2f cp = cauldron.getPosition();
    sf::Vector2f cs = cauldron.getSize();

    // Ingredient count above the cauldron
    sf::Text countText(font, std::to_string(placedCount()) + "/4", 20);
    countText.setFillColor(sf::Color(170, 235, 195));
    countText.setPosition({ cp.x + cs.x / 2.f - 15.f, cp.y - 50.f });
    w.draw(countText);

    // Brewing timer bar above the cauldron
    if (brewing) {
        sf::RectangleShape bg({ cs.x, 8.f });
        bg.setPosition({ cp.x, cp.y - 20.f });
        bg.setFillColor(sf::Color(40, 40, 40));

        float ratio = brewTimer / brewTime;
        sf::RectangleShape fill({ cs.x * ratio, 8.f });
        fill.setPosition(bg.getPosition());
        fill.setFillColor(sf::Color(120, 255, 160));

        w.draw(bg);
        w.draw(fill);
    }

    witch.draw(w, solids);
    witch.drawTimerBar(w);

    sf::Vector2f wp = witch.getPosition();
    if (witch.isAsleep()) {
        sf::Text zzz(font, "ZZZ", 22);
        zzz.setFillColor(sf::Color(120, 220, 255));
        zzz.setPosition({ wp.x - 18.f, wp.y - 80.f });
        w.draw(zzz);
    }
    else if (witch.isAlertActive()) {
        sf::Text alert(font, "!", 28);
        alert.setFillColor(sf::Color::Red);
        alert.setPosition({ wp.x - 5.f, wp.y - 84.f });
        w.draw(alert);
    }
}