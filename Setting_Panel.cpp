#include "Setting_Panel.h"

static void fill (SDL_Renderer* r, const SDL_Rect& rect, Uint8 R, Uint8 G, Uint8 B, Uint8 A=255)
{
    SDL_SetRenderDrawColor(r, R, G, B, A);
    SDL_RenderFillRect(r, &rect);
}
static void outline (SDL_Renderer* r, const SDL_Rect& rect, Uint8 R, Uint8 G, Uint8 B, Uint8 A=255)
{
    SDL_SetRenderDrawColor(r, R, G, B, A);
    SDL_RenderDrawRect(r, &rect);
}
static bool in_rect (int x, int y, const SDL_Rect& rect)
{
    return (x>=rect.x && x<rect.x+rect.w && y>=rect.y && y<rect.y+rect.h);
}
static void draw_text (SDL_Renderer* r, TTF_Font* f, const string& text, int x, int y, SDL_Color c)
{
    if (!f || text.empty())
        return;
    SDL_Surface* s = TTF_RenderText_Blended(f, text.c_str(), c);
    if (!s)
        return;
    SDL_Texture* t = SDL_CreateTextureFromSurface(r, s);
    if (t)
    {
        SDL_Rect dst {x, y, s->w, s->h};
        SDL_RenderCopy(r, t, nullptr, &dst);
        SDL_DestroyTexture(t);
    }
    SDL_FreeSurface(s);
}
static void begin_text_input (SettingPanel* s)
{
    if (!s->textInputOn)
    {
        SDL_StartTextInput();
        s->textInputOn = true;
    }
}
static void end_text_input (SettingPanel* s)
{
    if (s->textInputOn)
    {
        SDL_StopTextInput();
        s->textInputOn = false;
    }
}

static void add_num (string& s,  const char* add, bool allowDot, size_t maxLen)
{
    if (!add) return;
    for (const char* p=add;*p && s.size()<maxLen;++p)
    {
        bool dig = (*p>='0' && *p<='9');
        bool minus = (*p =='-' && s.empty());
        bool dot = (allowDot && *p=='.' && s.find('.')==string::npos && !s.empty());
        if (dig || minus || dot)
            s.push_back(*p);
    }
}
static int clamp01 (int v)
{
    return (v<0 ? 0 : (v>1 ? 1 : v));
}
struct PanelLayout {
    SDL_Rect header;
    SDL_Rect closeBtn;
    SDL_Rect bgToggle;
    SDL_Rect bgThumb[2];
    SDL_Rect bgLabel[2];
    SDL_Rect browseBtn;
    SDL_Rect sprToggle;
    SDL_Rect sprIcon[2];
    SDL_Rect sprLabel[2];
    SDL_Rect visBtn;
    SDL_Rect nameField;
    SDL_Rect xField;
    SDL_Rect yField;
    SDL_Rect sizeField;
    SDL_Rect rotField;
    int totalH;
};
static PanelLayout compute_layout(const SettingPanel* s) {
    PanelLayout L{};
    const int pad = 10;
    int x = s->bounds.x + pad;
    int y = s->bounds.y + pad;
    int iw = s->bounds.w - pad*2;

    L.header = {x, y, iw, 26};
    L.closeBtn = {x + iw - 24, y + 2, 22, 22};
    y += 32;

    L.bgToggle = {x, y, iw, 24};
    y += 30;

    if (s->BgSectionOpen) {
        int half = (iw-6)/2;
        L.bgThumb[0] = {x, y, half, 48};
        L.bgThumb[1] = {x+half+6, y, half, 48};
        L.bgLabel[0] = {x, y+50, half, 16};
        L.bgLabel[1] = {x+half+6, y+50, half, 16};
        y+=70;
        L.browseBtn = {x, y, iw, 26};
        y += 34;
    }
    else
        L.browseBtn = {0,0,0,0};

    L.sprToggle = {x, y, iw, 24};
    y+=30;

    if (s->SpriteSectionOpen)
    {
        int half = (iw-6)/2;
        L.sprIcon[0] = {x, y, 44, 44};
        L.sprIcon[1] = {x+52, y, 44, 44};
        L.visBtn = {x+iw-78, y+10, 78, 26};
        L.sprLabel[0] = {x, y+46, 44, 14};
        L.sprLabel[1] = {x+52, y+46, 44, 14};
        y+=64;
        L.nameField = {x, y, iw, 26};
        y+=32;
        L.xField = {x, y, half, 26};
        L.yField = {x+half+6, y, half, 26};
        y+=32;
        L.sizeField = {x, y, half, 26};
        L.rotField = {x+half+6, y, half, 26};
        y+=32;
    }
    else
    {
        L.nameField = L.xField = L.yField = L.sizeField = L.rotField = {0,0,0,0};
        L.sprIcon[0] = L.sprIcon[1] = L.visBtn = {0,0,0,0};
        L.sprLabel[0] = L.sprLabel[1] = {0,0,0,0};
    }

    L.totalH = (y+pad)-s->bounds.y;
    return L;
}
static void sync_edit_buf(SettingPanel* sp)
{
    const spriteInfo& s = sp->sprites[clamp01(sp->activeSprite)];
    switch (sp->editField)
    {
        case EDIT_NAME:
            sp->editBuf = s.name;
            break;
        case EDIT_X:
            sp->editBuf = to_string((int)(s.x));
            break;
        case EDIT_Y:
            sp->editBuf = to_string((int)(s.y));
            break;
        case EDIT_SIZE:
            sp->editBuf = to_string((int)(s.size*100));
            break;
        case EDIT_ROTATION:
            sp->editBuf = to_string((int)(s.rotation));
            break;
        default:
            break;
    }
}

static void apply_edit_buf (SettingPanel* sp) {
    spriteInfo& s = sp->sprites[clamp01(sp->activeSprite)];
    try {
        switch (sp->editField) {
            case EDIT_NAME:
                if (!sp->editBuf.empty())
                    s.name = sp->editBuf;
                break;
            case EDIT_X:
                if (!sp->editBuf.empty() && sp->editBuf!="-")
                    s.x = stod(sp->editBuf);
                break;
            case EDIT_Y:
                if (!sp->editBuf.empty() && sp->editBuf!="-")
                    s.y = stod(sp->editBuf);
                break;
            case EDIT_SIZE:
                if (!sp->editBuf.empty() && sp->editBuf != "-")
                {
                    double v = stod(sp->editBuf);
                    s.size = max(0.1, v/100);
                }
                break;
            case EDIT_ROTATION:
                if (!sp->editBuf.empty() && sp->editBuf !="-")
                    s.rotation = stod(sp->editBuf);
                break;
            default: break;
        }
    }
    catch (...)
    {}
}
static string field_display (const SettingPanel* sp, EditField f)
{
    const spriteInfo& s = sp->sprites[clamp01(sp->activeSprite)];
    switch (f)
    {
        case EDIT_NAME:
            return s.name;
        case EDIT_X:
            return to_string((int)(s.x));
        case EDIT_Y:
            return to_string((int)(s.y));
        case EDIT_SIZE:
            return to_string((int)(s.size*100))+"%";
        case EDIT_ROTATION:
            return to_string((int)(s.rotation))+" deg";
        default:
            return "";
    }
}
static void stop_any_drag (SettingPanel* s)
{
    s->sprites[0].dragging = false;
    s->sprites[1].dragging = false;
}
static void start_edit (SettingPanel* s, EditField f)
{
    s->editField = f;
    sync_edit_buf(s);
    begin_text_input(s);
}
void setting_init (SettingPanel* s, SDL_Renderer* r, TTF_Font* font)
{
    s->renderer = r;
    s->font = font;
    s->bounds = {0, 0, 300, 400};  // position is set by UI::updateLayout
    s->open = false;               // starts CLOSED; Settings button toggles it
    s->activeBg = 0;
    s->activeSprite = 0;
    s->BgSectionOpen = false;      // collapsed by default to save space
    s->SpriteSectionOpen = true;   // sprite section open by default
    s->editField = EDIT_NONE;
    s->editBuf.clear();
    s->textInputOn = false;
    s->browseRequested = false;

    for (int i = 0; i < 2; i++) {
        s->bgs[i]     = {"BG " + to_string(i+1), "", nullptr, nullptr};
        s->sprites[i] = {"", "", nullptr, 0, 0, 1.0, 0.0, true, false, 0, 0};
    }
}
void setting_set_bg_slot (SettingPanel* s, int idx, const string& name, const string& path, SDL_Texture* thumb, SDL_Texture* full)
{
    if (idx<0 || idx>1)
        return;
    s->bgs[idx].name  = name;
    s->bgs[idx].path  = path;
    s->bgs[idx].thumb = thumb;
    s->bgs[idx].full  = full;
}

void setting_replace_bg_slot(SettingPanel* s, int idx, const std::string& name, const std::string& path, SDL_Texture* thumb, SDL_Texture* full)
{
    setting_set_bg_slot (s, idx, name, path, thumb, full);
}

void setting_set_sprite_slot (SettingPanel* s, int idx, const std::string& name, const std::string& path, SDL_Texture* tex, double x, double y, double size, double rotation, bool visible)
{
    if (idx<0 || idx>1)
        return;
    s->sprites[idx].name = name;
    s->sprites[idx].imagePath = path;
    s->sprites[idx].texture = tex;
    s->sprites[idx].x = x;
    s->sprites[idx].y = y;
    s->sprites[idx].size = (size<=0 ? 1 : size);
    s->sprites[idx].rotation = rotation;
    s->sprites[idx].visible = visible;
    s->sprites[idx].dragging = false;
    s->sprites[idx].dragOffX = 0;
    s->sprites[idx].dragOffY = 0;
}
void setting_set_bounds (SettingPanel* s, const SDL_Rect& stagePanel)
{
    const int edge = 10;
    s->bounds.x = stagePanel.x +stagePanel.w - s->bounds.w - edge;
    s->bounds.y = stagePanel.y + stagePanel.h - s->bounds.h - edge;
}
SDL_Texture* setting_active_bg_texture (const SettingPanel* s)
{
    if (!s)
        return nullptr;
    int i = clamp01(s->activeBg);
    return s->bgs[i].full;
}

int setting_active_sprite_index (const SettingPanel* s)
{
    if (!s)
        return 0;
    return clamp01(s->activeSprite);
}
SDL_Texture* setting_active_sprite_texture (const SettingPanel* s)
{
    if (!s)
        return nullptr;
    int i = setting_active_sprite_index(s);
    return s->sprites[i].texture;
}
bool setting_active_sprite_visible (const SettingPanel* s)
{
    if (!s)
        return false;
    int i = setting_active_sprite_index(s);
    return s->sprites[i].visible;
}
double setting_active_sprite_rotation (const SettingPanel* s)
{
    if (!s) return 0.0;
    int i = setting_active_sprite_index(s);
    return s->sprites[i].rotation;
}

static SDL_Rect sprite_render_rect_by_index (const SettingPanel* sp, int idx)
{
    const spriteInfo& s = sp->sprites[idx];
    if (!s.texture || !s.visible)
        return {0,0,0,0};

    int w=0, h=0;
    SDL_QueryTexture(s.texture, nullptr, nullptr, &w, &h);
    int sw = (int)(w*s.size);
    int sh = (int)(h*s.size);

    return { (int)(s.x-sw/2), (int)(s.y-sh/2), sw, sh };
}
SDL_Rect setting_active_sprite_rect (const SettingPanel* s)
{
    if (!s)
        return {0,0,0,0};
    int i = setting_active_sprite_index(s);
    return sprite_render_rect_by_index(s, i);
}

SDL_Texture* setting_get_sprite_texture(const SettingPanel* s, int idx)
{
    if (!s || idx<0 || idx>1)
        return nullptr;
    return s->sprites[idx].texture;
}

bool setting_handle_event(SettingPanel* sp, const SDL_Event* e, const SDL_Rect& stagePanel)
{
    if (!sp || !e)
        return false;

    int i = setting_active_sprite_index(sp);
    spriteInfo& s = sp->sprites[i];

    if (s.visible && s.texture)
    {
        SDL_Rect sr = sprite_render_rect_by_index(sp, i);

        if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_LEFT)
        {
            if (in_rect(e->button.x, e->button.y, stagePanel) && in_rect(e->button.x, e->button.y, sr))
            {
                s.dragging = true;
                s.dragOffX = e->button.x-s.x;
                s.dragOffY = e->button.y-s.y;

                if (sp->editField==EDIT_X || sp->editField==EDIT_Y)
                    sync_edit_buf(sp);

                return true;
            }
        }

        if (e->type==SDL_MOUSEMOTION && s.dragging)
        {
            s.x = e->motion.x-s.dragOffX;
            s.y = e->motion.y-s.dragOffY;
            if (sp->editField==EDIT_X || sp->editField==EDIT_Y)
                sync_edit_buf(sp);

            return true;
        }

        if (e->type ==SDL_MOUSEBUTTONUP && e->button.button ==SDL_BUTTON_LEFT)
        {
            if (s.dragging)
            {
                s.dragging = false;
                return true;
            }

        }
    }

    if (sp->editField != EDIT_NONE)
    {
        if (e->type == SDL_TEXTINPUT)
        {
            if (sp->editField == EDIT_NAME)
            {
                if (sp->editBuf.size()<20)
                    sp->editBuf += e->text.text;
            }
            else
            {
                add_num (sp->editBuf, e->text.text, true, 10);
            }

            apply_edit_buf (sp);

            return true;
        }
        if (e->type == SDL_KEYDOWN)
        {
            SDL_Keycode sym = e->key.keysym.sym;

            if (sym == SDLK_BACKSPACE)
            {
                if (!sp->editBuf.empty())
                    sp->editBuf.pop_back();

                apply_edit_buf(sp);

                return true;
            }

            if (sym == SDLK_RETURN || sym == SDLK_ESCAPE)
            {
                sp->editField = EDIT_NONE;
                end_text_input(sp);
                return true;
            }
        }
    }

    if (!sp->open)
        return false;

    if (e->type != SDL_MOUSEBUTTONDOWN)
        return false;

    int mx = e->button.x;
    int my = e->button.y;

    if (!in_rect(mx, my, sp->bounds))
    {
        if (sp->editField != EDIT_NONE)
        {
            sp->editField = EDIT_NONE;
            end_text_input(sp);
            return true;
        }
        return false;
    }

    PanelLayout L = compute_layout(sp);

    if (in_rect(mx, my, L.closeBtn))
    {
        sp->open = false;
        sp->editField = EDIT_NONE;
        end_text_input(sp);
        stop_any_drag(sp);
        return true;
    }

    if (in_rect(mx, my, L.bgToggle))
    {
        sp->BgSectionOpen = !sp->BgSectionOpen;
        return true;
    }

    if (sp->BgSectionOpen)
    {
        if (in_rect(mx, my, L.bgThumb[0])) { sp->activeBg = 0; return true; }
        if (in_rect(mx, my, L.bgThumb[1])) { sp->activeBg = 1; return true; }
        if (in_rect(mx, my, L.browseBtn))  { sp->browseRequested = true; return true; }
    }

    if (in_rect(mx, my, L.sprToggle))
    {
        sp->SpriteSectionOpen = !sp->SpriteSectionOpen;
        return true;
    }

    if (sp->SpriteSectionOpen)
    {
        if (in_rect(mx, my, L.sprIcon[0]))
        {
            stop_any_drag(sp);
            sp->activeSprite = 0;
            if (sp->editField != EDIT_NONE)
                sync_edit_buf(sp);

            return true;
        }

        if (in_rect(mx, my, L.sprIcon[1]))
        {
            stop_any_drag(sp);
            sp->activeSprite = 1;
            if (sp->editField != EDIT_NONE)
                sync_edit_buf(sp);

            return true;
        }

        if (in_rect(mx, my, L.visBtn))
        {
            int i = setting_active_sprite_index(sp);
            sp->sprites[i].visible = !sp->sprites[i].visible;
            return true;
        }

        if (in_rect(mx, my, L.nameField))
        {
            start_edit(sp, EDIT_NAME); return true;
        }
        if (in_rect(mx, my, L.xField))
        {
            start_edit(sp, EDIT_X); return true;
        }
        if (in_rect(mx, my, L.yField))
        {
            start_edit(sp, EDIT_Y); return true;
        }
        if (in_rect(mx, my, L.sizeField))
        {
            start_edit(sp, EDIT_SIZE); return true;
        }
        if (in_rect(mx, my, L.rotField))
        {
            start_edit(sp, EDIT_ROTATION); return true;
        }
    }

    return true;
}

static void draw_field(SettingPanel* s, const SDL_Rect& rc, EditField ef, const std::string& prefix)
{
    const SDL_Color dark {20,20,20,255};
    bool editing = (s->editField == ef);

    fill(s->renderer, rc, 255,255,255,255);

    if (editing)
        outline(s->renderer, rc, 20,120,255,255);
    else
        outline(s->renderer, rc, 150,150,150,255);

    string val = editing ? (s->editBuf +"|") : field_display(s, ef);
    draw_text(s->renderer, s->font, prefix+val, rc.x+5, rc.y+4, dark);
}

void setting_render(SettingPanel* s)
{
    if (!s || !s->renderer)
        return;
    if (!s->open)
        return;

    PanelLayout L = compute_layout(s);
    s->bounds.h = L.totalH;

    // Clamp panel so it never goes above the top of the screen
    if (s->bounds.y < 4)
        s->bounds.y = 4;
    // Recompute layout after potential y adjustment
    L = compute_layout(s);
    s->bounds.h = L.totalH;

    const SDL_Color dark  {20,  20,  20,  255};
    const SDL_Color white {255, 255, 255, 255};
    const SDL_Color hint  {100, 100, 120, 255};

    // Panel background with drop shadow effect
    SDL_Rect shadow = {s->bounds.x + 4, s->bounds.y + 4, s->bounds.w, s->bounds.h};
    SDL_SetRenderDrawBlendMode(s->renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(s->renderer, 0, 0, 0, 60);
    SDL_RenderFillRect(s->renderer, &shadow);

    fill(s->renderer, s->bounds, 248, 248, 252, 245);
    outline(s->renderer, s->bounds, 80, 80, 100, 255);

    // Header bar
    fill(s->renderer, L.header, 60, 100, 200, 255);
    draw_text(s->renderer, s->font, "  Sprite & Background Settings",
              L.header.x + 4, L.header.y + 5, white);
    // Close button
    fill(s->renderer, L.closeBtn, 210, 60, 60, 255);
    outline(s->renderer, L.closeBtn, 160, 40, 40, 255);
    draw_text(s->renderer, s->font, "X", L.closeBtn.x + 6, L.closeBtn.y + 3, white);

    // ── Background section ──────────────────────────────────────
    fill(s->renderer, L.bgToggle, 220, 232, 248, 255);
    outline(s->renderer, L.bgToggle, 160, 180, 210, 255);
    draw_text(s->renderer, s->font,
              s->BgSectionOpen ? "v  Background" : ">  Background",
              L.bgToggle.x + 8, L.bgToggle.y + 4, dark);

    if (s->BgSectionOpen) {
        for (int i = 0; i < 2; i++) {
            if (s->bgs[i].thumb)
                SDL_RenderCopy(s->renderer, s->bgs[i].thumb, nullptr, &L.bgThumb[i]);
            else {
                // Placeholder gradient-ish colour
                Uint8 b = (Uint8)(190 + i * 20);
                fill(s->renderer, L.bgThumb[i], 160, 180, b, 255);
                draw_text(s->renderer, s->font,
                          s->bgs[i].name.empty() ? ("BG " + to_string(i+1)) : s->bgs[i].name,
                          L.bgThumb[i].x + 4, L.bgThumb[i].y + 16, white);
            }
            // Active highlight
            if (s->activeBg == i)
                outline(s->renderer, L.bgThumb[i], 30, 130, 255, 255);
            else
                outline(s->renderer, L.bgThumb[i], 150, 150, 150, 255);

            string lbl = s->bgs[i].name.empty() ? ("BG " + to_string(i+1)) : s->bgs[i].name;
            draw_text(s->renderer, s->font, lbl, L.bgLabel[i].x, L.bgLabel[i].y, dark);
        }

        fill(s->renderer, L.browseBtn, 235, 235, 250, 255);
        outline(s->renderer, L.browseBtn, 140, 140, 160, 255);
        draw_text(s->renderer, s->font, "+ Browse for image...",
                  L.browseBtn.x + 8, L.browseBtn.y + 4, dark);
    }

    // ── Sprite section ──────────────────────────────────────────
    fill(s->renderer, L.sprToggle, 220, 232, 248, 255);
    outline(s->renderer, L.sprToggle, 160, 180, 210, 255);
    draw_text(s->renderer, s->font,
              s->SpriteSectionOpen ? "v  Sprite" : ">  Sprite",
              L.sprToggle.x + 8, L.sprToggle.y + 4, dark);

    if (s->SpriteSectionOpen) {
        int activeIdx = setting_active_sprite_index(s);
        const spriteInfo& active = s->sprites[activeIdx];

        for (int i = 0; i < 2; i++) {
            if (s->sprites[i].texture)
                SDL_RenderCopy(s->renderer, s->sprites[i].texture, nullptr, &L.sprIcon[i]);
            else {
                Uint8 g = (Uint8)(190 + i * 25);
                fill(s->renderer, L.sprIcon[i], 180, g, 220, 255);
                string lbl = s->sprites[i].name.empty()
                             ? ("Spr " + to_string(i+1)) : s->sprites[i].name;
                draw_text(s->renderer, s->font, lbl,
                          L.sprIcon[i].x + 2, L.sprIcon[i].y + 14, white);
            }
            if (activeIdx == i)
                outline(s->renderer, L.sprIcon[i], 30, 130, 255, 255);
            else
                outline(s->renderer, L.sprIcon[i], 150, 150, 150, 255);

            string lbl = s->sprites[i].name.empty()
                         ? ("Spr " + to_string(i+1)) : s->sprites[i].name;
            draw_text(s->renderer, s->font, lbl, L.sprLabel[i].x, L.sprLabel[i].y, dark);
        }

        // Visible/Hide toggle button
        bool vis = active.visible;
        fill(s->renderer, L.visBtn, vis ? 80 : 200, vis ? 170 : 80, vis ? 80 : 80, 255);
        outline(s->renderer, L.visBtn, 100, 100, 100, 255);
        draw_text(s->renderer, s->font, vis ? "Hide" : "Show",
                  L.visBtn.x + 10, L.visBtn.y + 4, white);

        // Editable fields
        draw_field(s, L.nameField, EDIT_NAME, "Name: ");
        draw_field(s, L.xField,    EDIT_X,    "X: ");
        draw_field(s, L.yField,    EDIT_Y,    "Y: ");
        draw_field(s, L.sizeField, EDIT_SIZE, "Size: ");
        draw_field(s, L.rotField,  EDIT_ROTATION, "Rot: ");
    }
}