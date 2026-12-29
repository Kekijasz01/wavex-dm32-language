#include "language.h"
#include "settings.h"

#define LANGUAGE_BYTE  150
#define LANGUAGE_SHIFT 5
#define LANGUAGE_MASK  0xE0u

_Static_assert(UI_LANG_COUNT <= 8,
               "Too many languages for saved setting");

// English translations
static const char *const english[TXT_COUNT] = {
#define LANG_TEXT(key, value) [TXT_##key] = value,
#include "languages/en.inc"
#undef LANG_TEXT
};

// Hungarian translations
static const char *const hungarian[TXT_COUNT] = {
#define LANG_TEXT(key, value) [TXT_##key] = value,
#include "languages/hu.inc"
#undef LANG_TEXT
};

void ui_language_set(ui_language_t language)
{
    if ((unsigned)language >= UI_LANG_COUNT)
        language = UI_LANG_EN;

    uint8_t old = saved.x[LANGUAGE_BYTE];

    uint8_t updated = (uint8_t)(
        (old & ~LANGUAGE_MASK) |
        ((unsigned)language << LANGUAGE_SHIFT)
    );

    if (old != updated) {
        saved.x[LANGUAGE_BYTE] = updated;
        settings_dirty();
    }
}

ui_language_t ui_language_get(void)
{
    unsigned language =
        (saved.x[LANGUAGE_BYTE] & LANGUAGE_MASK)
        >> LANGUAGE_SHIFT;

    if (language >= UI_LANG_COUNT)
        return UI_LANG_EN;

    return (ui_language_t)language;
}

const char *ui_tr(ui_text_id_t id)
{
    if ((unsigned)id >= TXT_COUNT)
        return "?";

    const char *text;

    if (ui_language_get() == UI_LANG_HU)
        text = hungarian[id];
    else
        text = english[id];

    // Fall back to English if a translation is missing.
    if (!text)
        text = english[id];

    return text ? text : "?";
}

// The canonical English key for legacy status strings, regardless of the current language.
const char *ui_tr_english(ui_text_id_t id)
{
    if ((unsigned)id >= TXT_COUNT || !english[id])
        return "?";
    return english[id];
}
