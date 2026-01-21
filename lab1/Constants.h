#pragma once
#include <string>

constexpr auto TRIANGLE_FORMAT = "P1=%d,%d;P2=%d,%d;P3=%d,%d";
constexpr auto RECTANGLE_FORMAT = "P1=%d,%d;P2=%d,%d";
constexpr auto CIRCLE_FORMAT = "C=%d,%d;R=%d";

const sf::Color TRIANGLE_COLOR(0, 255, 0, 150);
const sf::Color RECTANGLE_COLOR(255, 0, 0, 150);
const sf::Color CIRCLE_COLOR(0, 0, 255, 150);

constexpr int WINDOW_WIDTH = 1200;
constexpr int WINDOW_HEIGHT = 800;
const sf::Color WINDOW_COLOR = sf::Color::White;

const std::string WINDOW_NAME = "Geometric Shapes";
const std::string INPUT_FILE_NAME = "input.txt";
const std::string OUTPUT_FILE_NAME = "output.txt";
const std::string PERIMETER_SYMBOL = ": P=";
const std::string AREA_SYMBOL = "; S=";
const std::string CIRCLE = "CIRCLE";
const std::string RECTANGLE = "RECTANGLE";
const std::string TRIANGLE = "TRIANGLE";
const std::string COMPOSITE = "COMPOSITE";
const std::string COLON_SYMBOL = ":";
const std::string COMMA_SYMBOL = ",";

constexpr auto DEFAULT_CIRCLE_PARAMS = "C=0,0;R=50";
constexpr auto DEFAULT_RECTANGLE_PARAMS = "P1=-50,-30;P2=50,30";
constexpr auto DEFAULT_TRIANGLE_PARAMS = "P1=0,-40;P2=-40,40;P3=40,40";

constexpr auto ADD_CIRCLE_LABEL = "Circle";
constexpr auto ADD_RECTANGLE_LABEL = "Rectangle";
constexpr auto ADD_TRIANGLE_LABEL = "Triangle";
constexpr auto FILL_LABEL = "Fill";

const sf::Color COLOR_RED = sf::Color::Red;
const sf::Color COLOR_GREEN = sf::Color::Green;
const sf::Color COLOR_BLUE = sf::Color::Blue;
const sf::Color COLOR_YELLOW = sf::Color::Yellow;

const std::string COLOR_LABELS[] = { "Red", "Green", "Blue", "Yellow" };
const sf::Color COLOR_VALUES[] = { COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_YELLOW };

const float THICKNESS_VALUES[] = { 2.f, 4.f, 6.f };
const std::string THICKNESS_LABELS[] = { "Thin", "Medium", "Thick" };

constexpr float BUTTON_WIDTH = 140.f;
constexpr float BUTTON_HEIGHT = 30.f;
constexpr float BUTTON_X = WINDOW_WIDTH - 160;
constexpr float BUTTON_Y_START = 50.f;
constexpr float BUTTON_Y_OFFSET = 40.f;

const std::string FONT_NAME = "arial.ttf";









 