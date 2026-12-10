#include "PotionRoom.h"
#include "../puzzle/TarotPuzzle.h"

PotionRoom::PotionRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Potion room", sf::Color(65, 35, 90),
        sf::Color(95, 60, 125)),
    witch({ 960.f, 560.f }, false)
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

bool PotionRoom::onInteract() {
    if (!near(cauldron)) return false;

    if (state.hasAll()) {
        puzzle = std::make_unique<TarotPuzzle>(font);
        activeSpot = -1;
        activeDoor = -1;
        frozen = true;
    }

    return true;
}

void PotionRoom::onPuzzleSolved() {
    ritualWaiting = true;
}

std::string PotionRoom::prompt() const {
    if (near(cauldron)) {
        if (state.hasAll()) return "Press E to cast the witch's prophecy";
        int count = 0;
        for (bool b : state.ingredients) {
            if (b) count++;
        }
        return "Need all 4 ingredients (" + std::to_string(count) + "/4)";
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

    witch.update(dt, player.getBounds(), player.isStealth(), solids);
    if (witch.caughtPlayer()) {
        state.goTo(SceneId::GameOver);
    }
}

void PotionRoom::drawWorld(sf::RenderWindow& w) {
    w.draw(cauldron);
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
