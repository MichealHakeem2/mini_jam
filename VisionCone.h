
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <cstdint>

namespace vis
{
    constexpr float PI = 3.14159265358979f;

    inline float toRad(float d)
    {
        return d * PI / 180.f;
    }

    inline float toDeg(float r)
    {
        return r * 180.f / PI;
    }

    inline float cross(sf::Vector2f a, sf::Vector2f b)
    {
        return a.x * b.y - a.y * b.x;
    }

    inline float raySegment(
        sf::Vector2f p,
        sf::Vector2f dir,
        sf::Vector2f a,
        sf::Vector2f b)
    {
        sf::Vector2f s = b - a;
        float denom = cross(dir, s);

        if (std::fabs(denom) < 0.000001f)
            return -1.f;

        sf::Vector2f ap = a - p;

        float t = cross(ap, s) / denom;
        float u = cross(ap, dir) / denom;

        if (t >= 0.f && u >= 0.f && u <= 1.f)
            return t;

        return -1.f;
    }

    inline float castRay(
        sf::Vector2f from,
        sf::Vector2f dir,
        float maxDist,
        const std::vector<sf::FloatRect>& solids)
    {
        float best = maxDist;

        for (const auto& r : solids)
        {
            float x0 = r.position.x;
            float y0 = r.position.y;
            float x1 = x0 + r.size.x;
            float y1 = y0 + r.size.y;

            sf::Vector2f tl(x0, y0);
            sf::Vector2f tr(x1, y0);
            sf::Vector2f bl(x0, y1);
            sf::Vector2f br(x1, y1);

            sf::Vector2f edges[4][2] =
            {
                {tl, tr},
                {tr, br},
                {br, bl},
                {bl, tl}
            };

            for (auto& edge : edges)
            {
                float t = raySegment(
                    from, dir, edge[0], edge[1]);

                if (t >= 0.f && t < best)
                    best = t;
            }
        }

        return best;
    }

    class VisionCone
    {
    public:

        sf::Vector2f origin{ 0.f, 0.f };

        float facingDeg = 0.f;
        float range = 250.f;
        float fovDeg = 60.f;

        int rays = 40;

        bool canSee(
            const sf::FloatRect& target,
            const std::vector<sf::FloatRect>& solids) const
        {
            float cx = target.position.x + target.size.x * 0.5f;

            sf::Vector2f points[3] =
            {
                {cx, target.position.y + target.size.y * 0.5f},
                {cx, target.position.y + 2.f},
                {cx, target.position.y + target.size.y - 2.f}
            };

            for (auto& p : points)
            {
                if (canSeePoint(p, solids))
                    return true;
            }

            return false;
        }

        sf::VertexArray buildMesh(
            const std::vector<sf::FloatRect>& solids,
            sf::Color color) const
        {
            sf::VertexArray mesh(
                sf::PrimitiveType::TriangleFan);

            mesh.append(sf::Vertex{ origin, color });

            float start = facingDeg - fovDeg * 0.5f;

            for (int i = 0; i <= rays; i++)
            {
                float angle = toRad(
                    start + fovDeg * i / rays);

                sf::Vector2f dir(
                    std::cos(angle),
                    std::sin(angle));

                float distance = castRay(
                    origin, dir, range, solids);

                sf::Color c = color;

                c.a = static_cast<std::uint8_t>(
                    color.a * (1.f - 0.6f * distance / range));

                mesh.append(
                    sf::Vertex{ origin + dir * distance, c });
            }

            return mesh;
        }

    private:

        bool canSeePoint(
            sf::Vector2f p,
            const std::vector<sf::FloatRect>& solids) const
        {
            sf::Vector2f v = p - origin;

            float dist = std::sqrt(
                v.x * v.x + v.y * v.y);

            if (dist < 0.001f)
                return true;

            if (dist > range)
                return false;

            float angle = toDeg(
                std::atan2(v.y, v.x));

            float diff = std::fmod(
                angle - facingDeg + 540.f, 360.f) - 180.f;

            if (std::fabs(diff) > fovDeg * 0.5f)
                return false;

            sf::Vector2f dir = v / dist;

            float hit = castRay(
                origin, dir, dist, solids);

            return hit >= dist - 0.5f;
        }
    };

    class AlertTimer
    {
    public:

        float duration = 2.f;
        float time = 0.f;

        bool triggered = false;

        void update(float dt, bool seeing)
        {
            if (triggered)
            {
                if (!seeing)
                    reset();

                return;
            }

            if (seeing)
            {
                time += dt;

                if (time >= duration)
                {
                    time = duration;
                    triggered = true;
                }
            }
            else
            {
                time = 0.f;
            }
        }

        float progress() const
        {
            return time / duration;
        }

        bool active() const
        {
            return time > 0.f && !triggered;
        }

        void reset()
        {
            time = 0.f;
            triggered = false;
        }
    };

}
