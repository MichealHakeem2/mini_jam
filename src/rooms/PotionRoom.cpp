#include "PotionRoom.h"
#include "../puzzle/TarotPuzzle.h"

PotionRoom::PotionRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Potion room", sf::Color(65, 35, 90),
        sf::Color(95, 60, 125)),
    witch({ 960.f, 560.f }, 440.f, 1180.f, false)
{
    setBackground("assets/backgrounds-scenes/potion room bg empty.png");

    addPropFit("assets/props/potion room/stairs.png", 30.f, 70.f, 240.f, 530.f);
    addPropFit("assets/props/potion room/barrel.png", 290.f, 355.f, 250.f, 245.f);
    addPropFit("assets/props/potion room/shef.png", 560.f, 160.f, 280.f, 55.f);
    addPropFit("assets/props/potion room/vent potion room.png", 710.f, 160.f, 245.f, 280.f);
    addPropFit("assets/props/potion room/ladel holder.png", 1040.f, 110.f, 220.f, 420.f);

    addPropFit("assets/props/potion room/cauldron no fire.png", 520.f, 360.f, 200.f, 240.f);

    addAnimatedProp({
        "assets/props/potion room/fire/1.png",
        "assets/props/potion room/fire/2.png",
        "assets/props/potion room/fire/3.png",
        "assets/props/potion room/fire/4.png"
    }, 570.f, 385.f, 100.f, 42.f, 10.f);

    addDoor(18.f, 415.f, 75.f, 185.f, SceneId::Kitchen, "Kitchen");

    addBox(340.f, 525.f, 75.f, 75.f);
    addBox(760.f, 525.f, 75.f, 75.f);

    cauldron.setSize({ 200.f, 240.f });
    cauldron.setPosition({ 520.f, 360.f });
    cauldron.setFillColor(sf::Color(50, 130, 90, 0));
    cauldron.setOutlineThickness(0.f);

    witchSoundBuffer.loadFromFile("assets/audio/witch attack.mp3");
    witchSound = std::make_unique<sf::Sound>(witchSoundBuffer);
}

int PotionRoom::placedCount() const {
    int count = 0;
    for (bool b : placed) {
        if (b) count++;
    }
    return count;
}

int PotionRoom::nextIngredient() const {
    for (int i = 0; i < 7; ++i) {
        if (state.ingredients[i] && !placed[i]) return i;
    }
    return -1;
}

bool PotionRoom::onInteract() {
    if (!near(cauldron)) return false;

    if (brewing) return true;

    if (placedCount() == 7) {
        puzzle = std::make_unique<TarotPuzzle>(font);
        activeSpot = -1;
        activeDoor = -1;
        frozen = true;
        return true;
    }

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
            return "Brewing... (" + std::to_string(count) + "/7)";

        if (count == 7)
            return "Press E to cast the witch's prophecy";

        if (nextIngredient() != -1)
            return "Press E to add an ingredient (" + std::to_string(count) + "/7)";

        return "Find more ingredients (" + std::to_string(count) + "/7 added)";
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

    if (brewing) {
        brewTimer -= dt;
        if (brewTimer <= 0.f) {
            brewTimer = 0.f;
            brewing = false;
        }
    }

    witch.update(dt, player.getBounds(), player.isStealth(), solids);

    bool alert = witch.isAlertActive();
    if (alert && !witchWasAlert && state.soundOn && witchSound)
        witchSound->play();
    witchWasAlert = alert;

    if (witch.caughtPlayer()) {
        state.goTo(SceneId::GameOver);
    }
}

void PotionRoom::drawWorld(sf::RenderWindow& w) {
    w.draw(cauldron);

    sf::Vector2f cp = cauldron.getPosition();
    sf::Vector2f cs = cauldron.getSize();

    sf::Text countText(font, std::to_string(placedCount()) + "/7", 20);
    countText.setFillColor(sf::Color(170, 235, 195));
    countText.setPosition({ cp.x + cs.x / 2.f - 15.f, cp.y - 50.f });
    w.draw(countText);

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