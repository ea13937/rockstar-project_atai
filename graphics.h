#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "globals.h"

inline void drawText(const Text& text)
{
    const Vector2 dimensions = MeasureTextEx(*text.font, text.str.c_str(), text.size * screenScale, text.spacing);

    const Vector2 pos = {
        (text.position.x * screenSize.x) - 0.5f * dimensions.x,
        (text.position.y * screenSize.y) - 0.5f * dimensions.y
    };

    DrawTextEx(*text.font, text.str.c_str(), pos, dimensions.y, text.spacing, text.color);
}

inline void InitGraphics()
{
    screenSize.x = static_cast<float>(GetScreenWidth());
    screenSize.y = static_cast<float>(GetScreenHeight());
    screenScale = std::min(screenSize.x, screenSize.y) / SCREEN_SCALE_DIVISOR;
    keySize = unscaledKeySize * screenScale;
}

inline void drawMenu()
{
    float size = std::min(screenSize.x, screenSize.y);
    Vector2 pos = {
        (screenSize.x - size) * 0.5f,
        (screenSize.y - size) * 0.5f
    };
    drawTexture(logotypeTexture, pos, size);
    drawText(menuText);
}

inline void drawScore()
{
    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.2f, 0.9f }
    };
    drawText(scoreText);
    Text comboText = {
        "Combo: " + std::to_string(combo),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.8f, 0.9f }
    };
    drawText(comboText);
}

inline void drawFretboard()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize;
    const float yLimit = screenSize.y * bridgeOffset;

    const float movementSpeed = keySize / static_cast<float>(reactionEpsilon * 2);
    const long long timeOffset = track[trackSize - 1].timestamp - dtmsSince(startTime);

    for (int delta = timeOffset, index = 0; delta > -trackSpacing; delta -= barsDistance, index++) {
        const float yOffset = yLimit - movementSpeed * delta;
        const Color barColor = (index % 2 == 0) ? LIGHTGRAY : GRAY;
        DrawLineEx({ xOffset, yOffset }, { xOffset + 4.0f * keySize, yOffset }, barsWidth, barColor);
    }

    for (int i = 0; i < 4; ++i) {
        const float stringX = xOffset + i * keySize + keySize * 0.5f;
        DrawLineEx({ stringX, 0 }, { stringX, yLimit }, stringWidth, WHITE);
    }

    DrawLineEx({ xOffset, yLimit }, { xOffset + 4.0f * keySize, yLimit }, stringWidth, WHITE);
}

inline void drawKeys()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize;
    const float yLimit = screenSize.y * bridgeOffset;
    const float movementSpeed = keySize / static_cast<float>(reactionEpsilon * 2);
    const long long currentTime = dtmsSince(startTime);

    for (int i = trackSize - 1; i >= 0; i--) {
        const KeyboardKey type = track[i].type;
        const long long ms = track[i].timestamp;

        long long remaining = ms - currentTime;

        float y = yLimit - movementSpeed * remaining;

        if (y >= 0 && y <= yLimit) {
            switch (track[i].type) {
            case KEY_ONE:
                drawTexture(key1Texture, { xOffset, y }, keySize);
                break;
            case KEY_TWO:
                drawTexture(key2Texture, { xOffset + keySize, y }, keySize);
                break;
            case KEY_THREE:
                drawTexture(key3Texture, { xOffset + 2 * keySize, y }, keySize);
                break;
            case KEY_FOUR:
                drawTexture(key4Texture, { xOffset + 3 * keySize, y }, keySize);
                break;
            }
        }
    }
}

inline void drawEndScreen()
{
    Text resultsText = {
        "Results",
        RED,
        &defaultFont,
        80.0f,
        3.0f,
        { 0.5f, 0.2f }
    };
    drawText(resultsText);
    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.4f }
    };
    drawText(scoreText);
    Text maxComboText = {
        "MaxCombo: " + std::to_string(maxCombo),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.6f }
    };
    drawText(maxComboText);
    Text missesText =
    {
        "Misses: " + std::to_string(misses),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.8f }
    };
    drawText(missesText);
}

#endif // GRAPHICS_H