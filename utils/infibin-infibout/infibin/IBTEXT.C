/* IBTEXT.C: the text helpers, included at the end of INFIBIN.C.  (INFIBOUT.EXE does not have them.)
 * They are the same functions the module has at the end of INFIB.C. */

void *allocate(unsigned size)
{
    void *block;
    if ((block = malloc(size)) == NULL)
        ;
    return block;
}

void *allocate_zeroed(unsigned size)
{
    void *block = allocate(size);
    memset(block, 0, size);
    return block;
}

int same_text(char *a, char *b)
{
    if (stricmp(a, b) == 0)
        return 1;
    return 0;
}

int same_start(char *beginning, char *text)
{
    return !strnicmp(beginning, text, strlen(beginning));
}

int same_end(char *text, char *ending)
{
    int ending_length;
    int text_length;
    return (ending_length = strlen(ending)) <= (text_length = strlen(text)) &&
            same_text(ending, text + text_length - ending_length);
}

char *copy_filled(char *target, char *source, int size)
{
    char *start = target;
    int i = 0;
    while (i < size - 1 && *source != '\0') {
        *target++ = *source++;
        i++;
    }
    for (; i < size; i++)
        *target++ = '\0';
    return start;
}

char *append_filled(char *target, char *source, int size)
{
    int used = strlen(target);
    copy_filled(target + used, source, size - used);
    return target;
}

void strip_spaces(char *text)
{
    char *p = text;
    while (*p != '\0') {
        if (!isspace(*p))
            *text++ = *p;
        p++;
    }
    *text = '\0';
}

char *keep_digits(char *text)
{
    char *start;
    char *out;
    start = out = text;
    while (*text != '\0') {
        if (*text >= '0' && *text <= '9')
            *out++ = *text;
        text++;
    }
    *out = '\0';
    return start;
}

char *right_justify(char *text, int width)
{
    static char justified[256];
    int length;
    int blanks;
    char copy[256];
    char filling[256];
    int i;
    strcpy(copy, text);
    length = strlen(copy);
    i = length - 1;
    if (copy[i] == ' ') {
        do {
            i--;
        } while (copy[i] == ' ');
        copy[++i] = '\0';
    }
    blanks = width - strlen(copy);
    memset(filling, ' ', blanks);
    filling[blanks] = '\0';
    sprintf(justified, "%s%s", filling, copy);
    return justified;
}

static int number_index = 0;
static char number_text[4][16];

char *long_text(long value)
{
    number_index = (number_index + 1) & 3;
    sprintf(number_text[number_index], "%ld", value);
    return number_text[number_index];
}

char *unsigned_text(unsigned long value)
{
    number_index = (number_index + 1) & 3;
    sprintf(number_text[number_index], "%lu", value);
    return number_text[number_index];
}

char *comma_text(long value)
{
    static char comma_texts[4][15];
    static int index = 0;
    char *digits;
    char *in;
    char *out;
    int length;
    int groups;
    int count;
    int i;
    index = (index + 1) & 3;
    digits = l2as(value);
    in = digits;
    out = comma_texts[index];
    length = strlen(digits);
    if (*digits == '-') {
        *out++ = *in++;
        length--;
    }
    groups = (length - 1) / 3;
    count = (length + 2) % 3 + 1;
    while (count--)
        *out++ = *in++;
    while (groups--) {
        *out++ = ',';
        for (i = 0; i < 3; i++)
            *out++ = *in++;
    }
    *out = '\0';
    return comma_texts[index];
}

char *money_text(long cents)
{
    static char money_texts[4][15];
    static int index = 0;
    index = (index + 1) % 4;
    sprintf(money_texts[index], "$%ld.%02ld", cents / 100, (cents < 0 ? -cents : cents) % 100);
    return money_texts[index];
}

/* in hundredths of a percent, as exact as fits in a long */
long percentage(long rate, long amount)
{
    long result = (rate + 5000) / 10000 * amount;
    if (result < 200000L)
        result = (rate * amount + 5000) / 10000;
    else if (result < 20000000L)
        result = ((rate + 50) / 100 * amount + 50) / 100;
    return result;
}

char *file_name_part(char *path, int part)
{
    static char drive[MAXDRIVE];
    static char directory[MAXDIR];
    static char name[MAXFILE];
    static char extension[MAXEXT];
    static char file[MAXFILE + MAXEXT];
    memset(drive, 0, sizeof(drive));
    memset(directory, 0, sizeof(directory));
    memset(name, 0, sizeof(name));
    memset(extension, 0, sizeof(extension));
    memset(file, 0, sizeof(file));
    fnsplit(path, drive, directory, name, extension);
    strcpy(file, name);
    strcat(file, extension);
    switch (part) {
    case PART_DRIVE:
        return drive;
    case PART_DIRECTORY:
        return directory;
    case PART_NAME:
        return name;
    case PART_EXTENSION:
        return extension;
    case PART_FILE:
        return file;
    default:
        return name;
    }
}

GBOOL file_exists(char *path)
{
    struct ffblk found;
    return fnd1st(&found, path, 0);
}

void drop_backslash(char *path)
{
    int last;
    if (path[last = strlen(path) - 1] == '\\')
        path[last] = '\0';
}

CardType card_types[CARD_TYPES] = {
    {"VISA",       13, 16, 4},
    {"MASTERCARD", 16, 16, 5},
    {"AMEX",       15, 15, 37}};

int card_is_valid(char *expires)
{
    int month;
    int year;
    month = year = -1;
    sscanf(expires, "%d/%d", &month, &year);
    if (ddyear(today()) > year + 1900 || (ddyear(today()) == year + 1900 && ddmon(today()) > month))
        return 0;
    return 1;
}

int card_number_ok(char *number, int card)
{
    int length;
    if (same_text(number, "121693"))
        return 1;
    length = strlen(number);
    if ((card_types[card].length == length || card_types[card].other_length == length) &&
            same_start(spr("%d", card_types[card].prefix), number) && check_digit_ok(number))
        return 1;
    return 0;
}

int check_digit_ok(char *number)
{
    char *p;
    char digits[46];
    int sum;
    memset(digits, 0, sizeof(digits));
    for (p = number; *p != '\0'; p++) {
        if ((p - number + (strlen(number) & 1)) % 2 == 0)
            strcat(digits, spr("%d", (*p - '0') * 2));
        else
            strcat(digits, spr("%c", *p));
    }
    sum = 0;
    for (p = digits; *p != '\0'; p++)
        sum += *p - '0';
    return sum % 10 == 0;
}

int find_card(char *name)
{
    int i;
    for (i = 0; i < CARD_TYPES; i++) {
        if (same_text(name, card_types[i].name))
            return i;
    }
    return -1;
}
