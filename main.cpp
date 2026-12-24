#include "raylib.h"
#include <string>
using namespace std;
int main()
{
    // 1. Create window
    InitWindow(400, 550, "RayCalc Calculator");
    SetTargetFPS(60);
    // 2. Calculator buttons
    const char* buttons[4][4] =
    {
        {"7", "8", "9", "/"},
        {"4", "5", "6", "*"},
        {"1", "2", "3", "-"},
        {"C", "0", "=", "+"}
    };
    // 3. Display value
    string display = "0";
    // 4. Calculator variables
    double num1 = 0;
    double num2 = 0;
    char op = '\0';
    bool newNumber = false;
    // 5. Main loop
    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();
        // Check mouse clicks
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            for (int row = 0; row < 4; row++)
            {
                for (int col = 0; col < 4; col++)
                {
                    int x = 25 + col * 90;
                    int y = 190 + row * 80;
                    Rectangle button = {
                        (float)x,
                        (float)y,
                        75,
                        65
                    };
                    // Check if button is clicked
                    if (CheckCollisionPointRec(mouse, button))
                    {
                        string value = buttons[row][col];
                        // Number buttons
                        if (value >= "0" && value <= "9")
                        {
                            if (newNumber || display == "0")
                            {
                                display = value;
                                newNumber = false;
                            }
                            else if (display.length() < 12)
                            {
                                display += value;
                            }
                        }
                        // Clear button
                        else if (value == "C")
                        {
                            display = "0";
                            num1 = 0;
                            num2 = 0;
                            op = '\0';
                            newNumber = false;
                        }
                        // Operator buttons
                        else if (value == "+" ||
                                 value == "-" ||
                                 value == "*" ||
                                 value == "/")
                        {
                            num1 = stod(display);
                            op = value[0];
                            newNumber = true;
                        }
                        // Equal button
                        else if (value == "=")
                        {
                            if (op != '\0')
                            {
                                num2 = stod(display);
                                double result = 0;
                                if (op == '+')
                                    result = num1 + num2;
                                else if (op == '-')
                                    result = num1 - num2;
                                else if (op == '*')
                                    result = num1 * num2;
                                else if (op == '/')
                                {
                                    if (num2 == 0)
                                    {
                                        display = "Error";
                                        op = '\0';
                                        newNumber = true;
                                        continue;
                                    }
                                    result = num1 / num2;
                                }
                                display = to_string(result);
                                // Remove unnecessary zeros
                                while (display.find('.') != string::npos &&
                                       display.back() == '0')
                                {
                                    display.pop_back();
                                }
                                if (display.back() == '.')
                                    display.pop_back();
                                op = '\0';
                                newNumber = true;
                            }
                        }
                    }
                }
            }
        }
        // 6. Draw calculator
        BeginDrawing();
        ClearBackground(Color{25, 20, 40, 255});
        // Title
        DrawText("RAYCALC", 135, 20, 25, WHITE);
        DrawText("C++ CALCULATOR", 140, 50, 12, LIGHTGRAY);
        // Display screen
        DrawRectangleRounded(
            {25, 85, 350, 80},
            0.2, 10,
            Color{55, 45, 75, 255}
        );
        // Display number
        int fontSize = display.length() > 10 ? 22 : 32;
        int textWidth = MeasureText(display.c_str(), fontSize);
        DrawText(
            display.c_str(),
            355 - textWidth,
            108,
            fontSize,
            WHITE
        );
        // Draw buttons
        for (int row = 0; row < 4; row++)
        {
            for (int col = 0; col < 4; col++)
            {
                int x = 25 + col * 90;
                int y = 190 + row * 80;
                Rectangle button = {
                    (float)x,
                    (float)y,
                    75,
                    65
                };
                bool hover = CheckCollisionPointRec(mouse, button);
                Color buttonColor = Color{85, 65, 115, 255};
                if (buttons[row][col][0] == '+' ||
                    buttons[row][col][0] == '-' ||
                    buttons[row][col][0] == '*' ||
                    buttons[row][col][0] == '/')
                {
                    buttonColor = Color{130, 90, 180, 255};
                }
                if (buttons[row][col][0] == '=')
                {
                    buttonColor = Color{165, 110, 220, 255};
                }
                if (buttons[row][col][0] == 'C')
                {
                    buttonColor = Color{110, 65, 125, 255};
                }
                if (hover)
                {
                    buttonColor = Color{190, 145, 235, 255};
                }
                DrawRectangleRounded(
                    button,
                    0.2, 10,
                    buttonColor
                );
                int width = MeasureText(buttons[row][col], 25);
                DrawText(
                    buttons[row][col],
                    x + (75 - width) / 2,
                    y + 18,
                    25,
                    WHITE
                );
            }
        }
        // Footer
        DrawText("Made with C++ and raylib",
                 105, 525, 13, LIGHTGRAY);

        EndDrawing();
    }
    // 7. Close application
    CloseWindow();
    return 0;
}