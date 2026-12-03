#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

namespace {
struct Circle {
    float x;
    float y;
    float r;
};
    struct TangentResult {
        Vector2f p1;
        Vector2f p2;
        Vector2f dir;
    };
}

static CircleShape createCircle(Circle data, float thickness) {
    CircleShape shape(data.r);
    shape.setOrigin(Vector2f(data.r, data.r));
    shape.setPosition(Vector2f(data.x, data.y));
    shape.setFillColor(Color::Transparent);
    shape.setOutlineThickness(thickness / 2);
    shape.setOutlineColor(Color(51, 44, 122));
    return shape;
}

static vector<TangentResult> CuteTangents(Circle c1, Circle c2) {
    vector<TangentResult> results;

    const float dx = c2.x - c1.x;
    const float dy = c2.y - c1.y;
    const float d2 = dx * dx + dy * dy;
    const float d = sqrt(d2);

    if (d < 0.0001f) return results;

    for ( const float k : {1.0f, -1.0f}) {
        const float dr = c1.r - k * c2.r;
        float h = d2 - dr * dr;

        if (h < -0.01f) continue;
        if (h < 0.0f) h = 0.0f;

        const float sqrtH = sqrt(h);

        const float vx = dx / d;
        const float vy = dy / d;

        for (const float sign : {1.0f,-1.0f}) {
            const float nx = (dr * vx - sign * sqrtH * vy) / d;
            const float ny = (dr * vy + sign * sqrtH * vx) / d;

            const Vector2f p1(c1.x + c1.r * nx, c1.y + c1.r * ny);
            const Vector2f p2(c2.x + k * c2.r * nx, c2.y + k * c2.r * ny);
            const Vector2f dir(-ny, nx);

            TangentResult res;
            res.p1 = p1;
            res.p2 = p2;
            res.dir = dir;
            results.push_back(res);

            if (sqrtH < 0.001f) break;
        }
    }
    return results;
}

int main() {
    Circle c1{}, c2{};

    cout << "Enter the parameters of the first circle" << endl;
    cout << "Enter the x of the centre" << endl;
    cin >> c1.x;
    cout << "Enter the y of the centre" << endl;
    cin >> c1.y;
    cout << "Enter the radius of the circle" << endl;
    cin >> c1.r;

    cout << "Enter the parameters of the second circle" << endl;
    cout << "Enter the x of the centre" << endl;
    cin >> c2.x;
    cout << "Enter the y of the centre" << endl;
    cin >> c2.y;
    cout << "Enter the radius of the circle" << endl;
    cin >> c2.r;

    if (c1.r <= 0 || c2.r <= 0) {
        cout << "The radius of the circle must be greater than 0." << endl;
        return 1;
    }

    const float dx = c2.x - c1.x;
    const float dy = c2.y - c1.y;
    float dist = sqrt(dx * dx + dy * dy);
    if (dist < 0.0001f && abs(c1.r - c2.r) < 0.0001f) {
        cout << "The circles match completely, there are infinitely many tangents" << endl;
    }

    RenderWindow window(VideoMode(Vector2u(800, 600)), "Tangents two circles");
    window.setFramerateLimit(60);

    float minx = min(c1.x - c1.r, c2.x - c2.r);
    float miny = min (c1.y - c1.r, c2.y - c2.r);
    float maxx = max(c1.x + c1.r, c2.x + c2.r);
    float maxy = max(c1.y + c1.r, c2.y + c2.r);
    float thickness = max(maxy - miny, maxx - minx) * 0.01;

    View view(sf::FloatRect(sf::Vector2f(minx, maxy),sf::Vector2f(maxx - minx, miny - maxy)));
    window.setView(view);


    CircleShape shape1 = createCircle(c1, thickness);
    CircleShape shape2 = createCircle(c2, thickness);

    vector<TangentResult> tangents = CuteTangents(c1, c2);

    cout << "Found " << tangents.size() << " tangents" << endl;
    cout << fixed << setprecision(2);

    for (size_t i = 0; i < tangents.size(); ++i) {
        cout << "\nTangent " << (i + 1) << ":" << endl;
        cout << "Point on Circle 1: (" << tangents[i].p1.x << ", " << tangents[i].p1.y << ")" << endl;
        cout << "Point on Circle 2: (" << tangents[i].p2.x << ", " << tangents[i].p2.y << ")" << endl;
    }

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<Event::Closed>()) {
                window.close();
            }
        }

        window.clear(Color(152, 146, 209));
        window.draw(shape1);
        window.draw(shape2);

        for (const auto& t : tangents) {

            RectangleShape line(Vector2f(2000.0f, thickness));
            line.setOrigin(Vector2f(1000.0f, thickness / 2));
            line.setPosition(t.p1);

            float angle = atan2(t.dir.y, t.dir.x) * 180.0f / 3.14159f;
            line.setRotation(degrees(angle));
            line.setFillColor(Color(30, 30, 30));
            window.draw(line);

            CircleShape point1(thickness);
            point1.setOrigin(Vector2f(thickness, thickness));
            point1.setPosition(t.p1);
            point1.setFillColor(Color(0, 30, 50));
            window.draw(point1);

            CircleShape point2(thickness);
            point2.setOrigin(Vector2f(thickness, thickness));
            point2.setPosition(t.p2);
            point2.setFillColor(Color(0, 30, 50));
            window.draw(point2);
        }

        window.display();
    }
    return 0;
}