#include "rendering.h"
#include "SDL3/SDL_blendmode.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_surface.h"
#include "button.h"
#include "camera.h"
#include "common.h"
#include "fontLibrary.h"
#include "spriteLibrary.h"
#include <string>
#include <vector>
#include <cassert>
#include <cstddef>
#include <cstdint>

void RenderSprite_World(SpriteRenderInfo spriteRenderInfo, SDL_Renderer* renderer, const Camera* camera, float x, float y, float scale, float alpha, bool flipped){
  int frame = spriteRenderInfo.frame;
  Sprite* sprite = spriteRenderInfo.sprite;
  SDL_FRect tilesetRect;
  if(GetSpriteCount(sprite) > 1){
    int width = sprite->width / sprite->sprite_count_x;
    int height = sprite->height / sprite->sprite_count_y;
    tilesetRect.w = width;
    tilesetRect.h = height;
    Convert1DTo2D(frame, sprite->sprite_count_x, &tilesetRect.x, &tilesetRect.y);
    tilesetRect.x *= width;
    tilesetRect.y *= height;
  }
  else{
    tilesetRect.w = sprite->width;
    tilesetRect.h = sprite->height;
    tilesetRect.x = 0;
    tilesetRect.y = 0; 
  }
  SDL_FRect rect;
  rect.x = x;
  rect.y = y;
  float final_scale = UPSCALE_FACTOR * scale; 
  rect.w = tilesetRect.w * final_scale;
  rect.h = tilesetRect.h * final_scale;
  // rect.x -= sprite->pivot_x * final_scale;
  // rect.y -= sprite->pivot_y * final_scale;

  if(camera != NULL){
  rect.x -= camera->camera_x;
  rect.y -= camera->camera_y;
  }

  
  SDL_SetTextureScaleMode(sprite->texture, SDL_SCALEMODE_PIXELART);
  SDL_SetTextureAlphaModFloat(sprite->texture, alpha);
  SDL_FlipMode flip = (flipped || spriteRenderInfo.flipped_x) ? SDL_FlipMode::SDL_FLIP_HORIZONTAL : SDL_FlipMode::SDL_FLIP_NONE;
  SDL_RenderTextureRotated(renderer, sprite->texture, &tilesetRect, &rect, 0, 0, flip);
}

int GetButtonFrame(Button* button) {
    switch (button->state) {
    case ButtonState::NEUTRAL:
        return 0;
    case ButtonState::HOVER:
        return 1;
    case ButtonState::PRESSED:
        return 2;
    default:
        return 0;
    }
}

void RenderButton(Button* button, bool is_selected, SDL_Renderer* renderer){
  SDL_Texture* texture =button->sprite->texture;
  SDL_FRect rect = button->rect;
  SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_PIXELART);
  uint8_t colorOverlay = is_selected ? 255: 230;
  SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
  SDL_SetTextureColorMod(texture, colorOverlay, colorOverlay, colorOverlay);

  int frame = GetButtonFrame(button);
  int cols = (button->sprite->sprite_count_x < 1) ? 1 : button->sprite->sprite_count_x;  // minst 1, så vi aldrig delar med 0
  if(frame >= cols) frame = cols - 1;   // bilder med färre rutor än tre visar sin sista ruta
  float frame_width = static_cast<float>(button->sprite->width) / cols;
  //float frame_width = static_cast<float>(button->sprite->width)/button->sprite->sprite_count_x;
  SDL_FRect src = {frame*frame_width, 0.0f, frame_width, static_cast<float>(button->sprite->height)};

  SDL_RenderTexture(renderer, texture, &src, &rect);
  //SDL_RenderTexture(renderer, button->sprite->texture, NULL, &rect);
  if(!IsStringEmpty(button->text)){
    float glyph_height = button->font->glyphs['H'].atlasPosition.h / 2.0;
    RenderText(button->font, button->text, renderer, nullptr, rect.x + (rect.w / 2.0), rect.y + (rect.h / 2.0) - glyph_height, Alignment::Centered);
  }
}

void RenderButton_Dynamic(Button* button, bool is_selected, SDL_Renderer* renderer){
  assert(button->sprite->sprite_count_x == 3);
  assert(button->sprite->sprite_count_y == 3);
  
  uint8_t colorOverlay = is_selected ? 255: 230;
  SDL_Texture* texture = button->sprite->texture;
  SDL_FRect rect = button->rect;

  float part_w = texture->w / 3.0;
  float part_h = texture->h / 3.0;
  float vertical_center_height  = rect.h - (part_h * 2);
  float horizontal_center_width = rect.w - (part_w * 2);

  float right_x  = rect.x + rect.w - part_w;
  float bottom_y = rect.y + rect.h - part_h;
  float center_y = rect.y + part_h;
  float center_x = rect.x + part_w;

  SDL_FRect topLeftdst       = {rect.x,    rect.y,   part_w,                   part_h                 };
  SDL_FRect topRightdst      = {right_x,   rect.y,   part_w,                   part_h                 };
  SDL_FRect topCenterdst     = {center_x,  rect.y,   horizontal_center_width,  part_h                 };
  SDL_FRect bottomLeftdst    = {rect.x,    bottom_y, part_w,                   part_h                 };
  SDL_FRect bottomRightdst   = {right_x,   bottom_y, part_w,                   part_h                 };
  SDL_FRect bottomCenterdst  = {center_x,  bottom_y, horizontal_center_width,  part_h                 };
  SDL_FRect centerLeftdst    = {rect.x,    center_y, part_w,                   vertical_center_height };
  SDL_FRect centerRightdst   = {right_x,   center_y, part_w,                   vertical_center_height };
  SDL_FRect centerdst        = {center_x,  center_y, horizontal_center_width,  vertical_center_height };

  SDL_FRect topLeftsrc      = {0,          0,          part_w, part_h};
  SDL_FRect topRightsrc     = {part_w * 2, 0,          part_w, part_h};
  SDL_FRect topCentersrc    = {part_w * 1, 0,          part_w, part_h};
  SDL_FRect bottomLeftsrc   = {0,          part_h * 2, part_w, part_h};
  SDL_FRect bottomRightsrc  = {part_w * 2, part_h * 2, part_w, part_h};
  SDL_FRect bottomCentersrc = {part_w * 1, part_h * 2, part_w, part_h};
  SDL_FRect centerLeftsrc   = {0,          part_h * 1, part_w, part_h};
  SDL_FRect centerRightsrc  = {part_w * 2, part_h * 1, part_w, part_h};
  SDL_FRect centersrc       = {part_w * 1, part_h * 1, part_w, part_h};

  SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_PIXELART);
  SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
  SDL_SetTextureColorMod(texture, colorOverlay, colorOverlay, colorOverlay);

  SDL_RenderTexture(renderer, texture, &topLeftsrc,      &topLeftdst      );
  SDL_RenderTexture(renderer, texture, &topCentersrc,    &topCenterdst    );
  SDL_RenderTexture(renderer, texture, &bottomCentersrc, &bottomCenterdst );
  SDL_RenderTexture(renderer, texture, &centerLeftsrc,   &centerLeftdst   );
  SDL_RenderTexture(renderer, texture, &centerRightsrc,  &centerRightdst  );
  SDL_RenderTexture(renderer, texture, &bottomLeftsrc,   &bottomLeftdst   );
  SDL_RenderTexture(renderer, texture, &topRightsrc,     &topRightdst     );
  SDL_RenderTexture(renderer, texture, &bottomRightsrc,  &bottomRightdst  );
  SDL_RenderTexture(renderer, texture, &centersrc,       &centerdst       );

  if(!IsStringEmpty(button->text)){
    float glyph_height = button->font->glyphs['H'].atlasPosition.h / 2.0;
    RenderText(button->font, button->text, renderer, nullptr, rect.x + (rect.w / 2.0), rect.y + (rect.h / 2.0) - glyph_height, Alignment::Centered);
  }
}

void RenderText(FontAtlas* atlas, const char* text, SDL_Renderer* renderer, Camera* camera, const float x, const float y, Alignment mode){
  assert(atlas->atlasTexture != nullptr);
  float draw_position_x = x;
  float draw_position_y = y;
  if(camera != nullptr){
    draw_position_x -= camera->camera_x;
    draw_position_y -= camera->camera_y;
  }

  if(mode == Alignment::Centered){
    float totalWidth = 0;
    for (int i = 0; text[i] != STOP_CHAR; i++) {
      totalWidth += atlas->glyphs[text[i]].atlasPosition.w;
    }
    draw_position_x -= totalWidth / 2.0;
  }
  
  for (int i = 0; text[i] != STOP_CHAR; i++) {
    Glyph glyph = atlas->glyphs[text[i]];
    SDL_FRect renderRectangle = {draw_position_x, draw_position_y, glyph.atlasPosition.w, glyph.atlasPosition.h};
    SDL_RenderTexture(renderer, atlas->atlasTexture, &glyph.atlasPosition, &renderRectangle);

    draw_position_x += glyph.atlasPosition.w;  
  }
}

void RenderTextWrapped(FontAtlas* atlas, const char* text, SDL_Renderer* renderer, Camera* camera, SDL_FRect box, Alignment mode){
    if (atlas == nullptr || text == nullptr || atlas->atlasTexture == nullptr)
        return;

    if (box.w <= 0.0f || box.h <= 0.0f || atlas->lineHeight <= 0.0f)
        return;

    // Returns the width of a character using the existing glyph atlas.
    auto GetGlyphWidth = [&](char character) -> float
    {
        unsigned char index = static_cast<unsigned char>(character);

        if (index >= FontAtlas::GLYPH_COUNT)
            return 0.0f;

        return atlas->glyphs[index].atlasPosition.w;
    };

    std::vector<std::string> lines;
    std::string currentLine;
    float currentLineWidth = 0.0f;

    int i = 0;

    while (text[i] != '\0')
    {
        // Explicit line break.
        if (text[i] == '\n')
        {
            lines.push_back(currentLine);
            currentLine.clear();
            currentLineWidth = 0.0f;
            i++;
            continue;
        }

        // Skip spaces at the beginning of a line.
        if (text[i] == ' ')
        {
            i++;
            continue;
        }

        // Find the next word.
        int wordStart = i;

        while (text[i] != '\0' &&
               text[i] != ' ' &&
               text[i] != '\n')
        {
            i++;
        }

        int wordLength = i - wordStart;

        std::string word(text + wordStart, wordLength);

        // Measure the word using glyph widths.
        float wordWidth = 0.0f;

        for (char character : word)
        {
            wordWidth += GetGlyphWidth(character);
        }

        float spaceWidth = GetGlyphWidth(' ');

        // If the word doesn't fit, start a new line.
        if (!currentLine.empty() &&
            currentLineWidth + spaceWidth + wordWidth > box.w)
        {
            lines.push_back(currentLine);
            currentLine.clear();
            currentLineWidth = 0.0f;
        }

        // Handle a word that is wider than the entire box.
        if (wordWidth > box.w)
        {
            if (!currentLine.empty())
            {
                lines.push_back(currentLine);
                currentLine.clear();
                currentLineWidth = 0.0f;
            }

            for (char character : word)
            {
                float characterWidth = GetGlyphWidth(character);

                if (!currentLine.empty() &&
                    currentLineWidth + characterWidth > box.w)
                {
                    lines.push_back(currentLine);
                    currentLine.clear();
                    currentLineWidth = 0.0f;
                }

                currentLine += character;
                currentLineWidth += characterWidth;
            }
        }
        else
        {
            // Add a separating space if this isn't the first word.
            if (!currentLine.empty())
            {
                currentLine += ' ';
                currentLineWidth += spaceWidth;
            }

            currentLine += word;
            currentLineWidth += wordWidth;
        }
    }

    // Add the final line.
    if (!currentLine.empty() || lines.empty())
    {
        lines.push_back(currentLine);
    }

    // Render each line, stopping at the bottom of the box.
    for (int line = 0; line < (int)lines.size(); line++)
    {
        float y = box.y + line * atlas->lineHeight;

        if (y + atlas->lineHeight > box.y + box.h)
            break;

        float x = box.x;

        if (mode == Alignment::Centered)
        {
            x += box.w / 2.0f;
        }

        RenderText(
            atlas,
            lines[line].c_str(),
            renderer,
            camera,
            x,
            y,
            mode
        );
    }
}
