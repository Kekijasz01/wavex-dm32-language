#include "language.h"

//static ui_language_t current_language = UI_LANG_EN;
static ui_language_t current_language = UI_LANG_HU;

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
    if ((unsigned)language < UI_LANG_COUNT)
        current_language = language;
    else
        current_language = UI_LANG_EN;
}

ui_language_t ui_language_get(void)
{
    return current_language;
}

const char *ui_tr(ui_text_id_t id)
{
    if ((unsigned)id >= TXT_COUNT)
        return "?";

    const char *text;

    if (current_language == UI_LANG_HU)
        text = hungarian[id];
    else
        text = english[id];

    // Fall back to English if a translation is missing.
    if (!text)
        text = english[id];

    return text ? text : "?";
}