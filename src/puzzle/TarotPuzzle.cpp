#include "TarotPuzzle.h"

#include <string>

static const char* slotNames[3] = { "Past", "Present", "Future" };
static const int solution[3] = { 2, 4, 5 };

TarotPuzzle::TarotPuzzle(const sf::Font& f)
    : font(f),
    castButton(f, "Cast", { 430.f, 630.f }, { 200.f, 48.f }),
    closeButton(f, "Close", { 980.f, 630.f }, { 150.f, 45.f })
{
    loadTextures();
    setupGeometry();

    for (int i = 0; i < CardCount + 1; i++)
        inHand[i] = false;

    for (int v = 1; v <= CardCount; v++)
        inHand[v] = true;
}

void TarotPuzzle::loadTextures()
{
    for (int i = 0; i < CardCount; i++)
    {
        texLoaded[i] = textures[i].loadFromFile(
            std::string("assets/puzzles/tarot/") + std::to_string(i + 1) + ".png");

        textures[i].setSmooth(true);
    }

    for (int i = 0; i < CardCount; i++)
    {
        if (texLoaded[i])
        {
            baseW = static_cast<float>(textures[i].getSize().x);
            baseH = static_cast<float>(textures[i].getSize().y);
            break;
        }
    }
}

void TarotPuzzle::setupGeometry()
{
    float handW = baseW * handScale;
    float total = CardCount * handW + (CardCount - 1) * handGap;

    handStartX = (1280.f - total) / 2.f;

    float slotW = baseW * slotScale;
    float slotTotal = SlotCount * slotW + (SlotCount - 1) * slotGap;

    slotStartX = (1280.f - slotTotal) / 2.f;
}

float TarotPuzzle::handCardX(int cardIndex) const
{
    return handStartX + cardIndex * (baseW * handScale + handGap);
}

sf::FloatRect TarotPuzzle::handRect(int value) const
{
    return sf::FloatRect(
        { handCardX(value - 1), handY },
        { baseW * handScale, baseH * handScale });
}

sf::FloatRect TarotPuzzle::slotRect(int slotIndex) const
{
    return sf::FloatRect(
        { slotStartX + slotIndex * (baseW * slotScale + slotGap), slotY },
        { baseW * slotScale, baseH * slotScale });
}

int TarotPuzzle::handCardAt(sf::Vector2f p) const
{
    for (int v = 1; v <= CardCount; v++)
    {
        if (inHand[v] && handRect(v).contains(p))
            return v;
    }

    return 0;
}

int TarotPuzzle::slotAt(sf::Vector2f p) const
{
    for (int i = 0; i < SlotCount; i++)
    {
        if (slotRect(i).contains(p))
            return i;
    }

    return -1;
}

void TarotPuzzle::placeSelectedInSlot(int slotIndex)
{
    if (selected == 0)
        return;

    int previous = slots[slotIndex];

    if (previous != 0)
        inHand[previous] = true;

    slots[slotIndex] = selected;
    inHand[selected] = false;
    selected = 0;
}

void TarotPuzzle::cast()
{
    for (int i = 0; i < SlotCount; i++)
    {
        if (slots[i] == 0)
        {
            status = "Place all three cards before casting.";
            statusTimer = 2.4f;
            return;
        }
    }

    bool correct = true;

    for (int i = 0; i < SlotCount; i++)
    {
        if (slots[i] != solution[i])
            correct = false;
    }

    if (correct)
    {
        solved = true;
        status = "The prophecy is fulfilled!";
        statusTimer = 999.f;
    }
    else
    {
        status = "The fates are silent. Try another arrangement.";
        statusTimer = 2.8f;
    }
}

void TarotPuzzle::handleEvent(const sf::Event& e, const sf::RenderWindow& w)
{
    if (closeButton.isClicked(e, w))
    {
        closed = true;
        return;
    }

    if (solved)
        return;

    if (const auto* m = e.getIf<sf::Event::MouseMoved>())
    {
        mousePos = w.mapPixelToCoords(m->position);
        hoveredHand = handCardAt(mousePos);
        hoveredSlot = slotAt(mousePos);
        return;
    }

    if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>())
    {
        if (m->button != sf::Mouse::Button::Left)
            return;

        sf::Vector2f p = w.mapPixelToCoords(m->position);

        if (castButton.isClicked(e, w))
        {
            cast();
            return;
        }

        int slot = slotAt(p);

        if (slot >= 0)
        {
            if (selected != 0)
            {
                placeSelectedInSlot(slot);
            }
            else if (slots[slot] != 0)
            {
                inHand[slots[slot]] = true;
                slots[slot] = 0;
            }

            return;
        }

        int card = handCardAt(p);

        if (card != 0)
            selected = (selected == card) ? 0 : card;
    }
}

void TarotPuzzle::update(float dt)
{
    // Close automatically a moment after the puzzle is solved
    if (solved && !closed)
    {
        solvedTimer += dt;

        if (solvedTimer >= kAutoCloseDelay)
            closed = true;
    }

    if (statusTimer > 0.f)
    {
        statusTimer -= dt;

        if (statusTimer <= 0.f && !solved)
            status.clear();
    }
}

void TarotPuzzle::drawCard(sf::RenderWindow& w, int value,
    const sf::FloatRect& rect) const
{
    if (value < 1 || value > CardCount)
        return;

    int i = value - 1;

    if (!texLoaded[i])
    {
        sf::RectangleShape r(rect.size);
        r.setPosition(rect.position);
        r.setFillColor(sf::Color(90, 70, 110));
        w.draw(r);

        sf::Text t(font, std::to_string(value), 42);
        t.setFillColor(sf::Color(255, 230, 180));

        sf::FloatRect b = t.getLocalBounds();
        t.setOrigin({ b.position.x + b.size.x / 2.f,
                      b.position.y + b.size.y / 2.f });
        t.setPosition({ rect.position.x + rect.size.x / 2.f,
                        rect.position.y + rect.size.y / 2.f });
        w.draw(t);
        return;
    }

    sf::Sprite s(textures[i]);
    s.setPosition(rect.position);
    s.setScale({ rect.size.x / baseW, rect.size.y / baseH });
    w.draw(s);
}

void TarotPuzzle::drawSlot(sf::RenderWindow& w, int slotIndex) const
{
    sf::FloatRect r = slotRect(slotIndex);

    sf::RectangleShape frame(r.size);
    frame.setPosition(r.position);
    frame.setFillColor(sf::Color(18, 12, 26, 200));
    frame.setOutlineThickness(2.f);
    frame.setOutlineColor(solved
        ? sf::Color(150, 245, 160)
        : sf::Color(205, 165, 90));
    w.draw(frame);

    if (slots[slotIndex] != 0)
    {
        drawCard(w, slots[slotIndex], r);
    }
    else
    {
        sf::Text q(font, "?", 56);
        q.setFillColor(sf::Color(120, 105, 135));

        sf::FloatRect b = q.getLocalBounds();
        q.setOrigin({ b.position.x + b.size.x / 2.f,
                      b.position.y + b.size.y / 2.f });
        q.setPosition({ r.position.x + r.size.x / 2.f,
                        r.position.y + r.size.y / 2.f });
        w.draw(q);
    }

    if (hoveredSlot == slotIndex && !solved)
    {
        sf::RectangleShape glow(r.size);
        glow.setPosition(r.position);
        glow.setFillColor(sf::Color::Transparent);
        glow.setOutlineThickness(3.f);
        glow.setOutlineColor(selected != 0
            ? sf::Color(255, 225, 130, 230)
            : sf::Color(190, 170, 220, 150));
        w.draw(glow);
    }
}

void TarotPuzzle::drawHand(sf::RenderWindow& w) const
{
    for (int v = 1; v <= CardCount; v++)
    {
        if (!inHand[v])
            continue;

        sf::FloatRect r = handRect(v);
        drawCard(w, v, r);

        if (selected == v)
        {
            sf::RectangleShape glow(r.size);
            glow.setPosition(r.position);
            glow.setFillColor(sf::Color::Transparent);
            glow.setOutlineThickness(3.f);
            glow.setOutlineColor(sf::Color(255, 225, 130, 240));
            w.draw(glow);
        }
        else if (hoveredHand == v)
        {
            sf::RectangleShape glow(r.size);
            glow.setPosition(r.position);
            glow.setFillColor(sf::Color::Transparent);
            glow.setOutlineThickness(2.f);
            glow.setOutlineColor(sf::Color(230, 215, 245, 150));
            w.draw(glow);
        }
    }
}

void TarotPuzzle::drawClues(sf::RenderWindow& w) const
{
    const char* lines[3] = {
        "The Present is twice the Past.",
        "The Future is the Present plus one.",
        "Together, the three fates are eleven."
    };

    sf::RectangleShape panel({ 640.f, 90.f });
    panel.setPosition({ 320.f, 346.f });
    panel.setFillColor(sf::Color(24, 16, 32, 205));
    panel.setOutlineThickness(1.f);
    panel.setOutlineColor(sf::Color(150, 120, 180, 160));
    w.draw(panel);

    for (int i = 0; i < 3; i++)
    {
        sf::Text t(font, lines[i], 19);
        t.setPosition({ 348.f, 358.f + i * 27.f });
        t.setFillColor(sf::Color(225, 215, 235));
        w.draw(t);
    }
}

void TarotPuzzle::draw(sf::RenderWindow& w)
{
    sf::RectangleShape dim({ 1280.f, 720.f });
    dim.setFillColor(sf::Color(0, 0, 0, 178));
    w.draw(dim);

    sf::Text title(font, "The Witch's Prophecy", 34);
    title.setFillColor(sf::Color(255, 225, 180));
    title.setPosition({ 440.f, 46.f });
    w.draw(title);

    sf::Text subtitle(font, "Read the fates: Past, Present, Future", 18);
    subtitle.setFillColor(sf::Color(205, 195, 215));
    subtitle.setPosition({ 474.f, 94.f });
    w.draw(subtitle);

    for (int i = 0; i < SlotCount; i++)
    {
        sf::Text label(font, slotNames[i], 22);
        label.setFillColor(sf::Color(235, 215, 175));

        sf::FloatRect b = label.getLocalBounds();
        sf::FloatRect r = slotRect(i);

        label.setPosition({
            r.position.x + r.size.x / 2.f - b.position.x - b.size.x / 2.f,
            r.position.y - 32.f
            });

        w.draw(label);
    }

    for (int i = 0; i < SlotCount; i++)
        drawSlot(w, i);

    drawClues(w);
    drawHand(w);

    if (!status.empty())
    {
        sf::Text s(font, status, 20);
        s.setFillColor(solved
            ? sf::Color(150, 245, 160)
            : sf::Color(245, 150, 140));

        sf::FloatRect b = s.getLocalBounds();
        s.setPosition({ 640.f - b.position.x - b.size.x / 2.f, 600.f });
        w.draw(s);
    }

    if (!solved)
        castButton.draw(w);

    closeButton.draw(w);

    sf::Text help(font,
        "Click a card, then click a slot. Click a filled slot to take the card back.",
        16);
    help.setFillColor(sf::Color(185, 175, 200));

    sf::FloatRect hb = help.getLocalBounds();
    help.setPosition({ 640.f - hb.position.x - hb.size.x / 2.f, 690.f });
    w.draw(help);
}