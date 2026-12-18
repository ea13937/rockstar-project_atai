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
    const float timeOffset = track[trackSize-1].timestamp - dtmsSince(startTime);

    for (int delta = timeOffset; index = 0; delta > -trackSpacing; delta -= barsDistance, ++index) {
        long long yOffset = -delta * movementSpeed;
        if (yOffset > yLimit) break;
        if (yOffset < 0) continue;
        Color barColor = index % 2 ? GRAY : DARKGRAY;
        DrawLineEx({xOffset, yOffset}, {xOffset + keySize*4.0f, yOffset}, barsWidth, barColor)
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

        Texture2D keyTexture;

        switch (type) {
            case KEY_ONE:
            keyTexture = key1Texture;
            break;
            case KEY_TWO:
            keyTexture = key2Texture;
            break;
            case KEY_THREE:
            keyTexture = key3Texture;
            break;
            case KEY_FOUR:
            keyTexture = key4Texture;
            break;
        }

        Vector2 pos = {
            xOffset + (type - KEY_ONE) * keySize,
            yLimit - (ms - currentTime) * movementSpeed - 0.5f * keySize
        };

        if (pos.y > yLimit - 0.5f * keySize) {
            pos.y = yLimit - 0.5f * keySize;
        }

        drawTexture(keyTexture, pos, keySize);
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
        "Max Combo: " + std::to_string(maxCombo),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.5f }
    };
    drawText(maxComboText);

    Text missesText = {
        "Misses: " + std::to_string(misses),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.6f }
    };
    drawText(missesText);

    drawText(endSubtitle);
}

#endif // GRAPHICS_H
