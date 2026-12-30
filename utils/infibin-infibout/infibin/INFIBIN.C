/* INFIBIN.C: InfiBase import utility, INFIBIN.EXE (Worldgroup NT).
 *
 * Reads ads from INFIBASE.IN and stores them in INFIB.DAT. */
#include "gcomm.h"
#include "excphand.h"
#include "IBASE.H"

#define VERSION    "2.0"
#define ASCII_FILE "INFIBASE.IN"
#define DBASE_FILE "INFIBASE.DBF"

void show_usage(void);
void open_input(void);
void close_input(void);
int read_ad(void);
int read_ascii_ad(void);
void open_dbase(void);
void close_dbase(void);
void line_feeds_to_returns(void);
void show_ad(void);
void store_ad(void);
void save_attachment(long ad_id, char *stored, char *name, char *description);

int unused_0 = 0;
int next_in_sequence = 0;
int line_number = 0;

long highest_id;
char unused_1[20];
DFAFILE *ad_db;
char unused_2[4];
DFAFILE *attachment_db;
char unused_3[108];
AdRecord ad;
int file_type;
FILE *input;
char line[LINE_SIZE];

int main(int argc, char *argv[])
{
    int count;
TRY
    (void)argc;
    (void)argv;
    count = 0;
    if (!canRunUtil()) {
        MessageBox(NULL, "\nUnable to proceed, another Worldgroup process is active.", argv[0],
                MB_ICONSTOP | MB_TASKMODAL | MB_SETFOREGROUND);
        return 1;
    }
    initvid();
    file_type = 0;
    file_type = TYPE_ASCII;
    printf("INFIBASE Import Utility.  Version %s\n", VERSION);
    printf("(C) Copyright 1994, InfiNetwork.\n\n");
    ad_db = dfaOpen("INFIB.DAT", sizeof(AdRecord), NULL);
    attachment_db = dfaOpen("INFIBATT.DAT", sizeof(AttachmentRecord), NULL);
    dfaSetBlk(ad_db);
    highest_id = 0;
    if (dfaAcqHI(&ad, 0))
        highest_id = ad.id;
    open_input();
    while (read_ad()) {
        printf("processing record %d\r", count + 1);
        line_feeds_to_returns();
        store_ad();
        count++;
    }
    close_input();
    dfaClose(ad_db);
    dfaClose(attachment_db);
    printf("%d records processed.\n", count);
    clsvid();
    return 0;
EXCEPT
    return 1;
}

void show_usage(void)
{
    printf("\nThis program is executed with the following command line\n");
    printf("\n     INFIBIN <parameters>\n");
    printf("\nThese parameters define the import file type\n");
    printf("     -A      ASCII file\n");
    printf("             Import filename should be %s\n", ASCII_FILE);
    printf("     -D      DBase compatible file\n");
    printf("             Import filename should be %s\n", DBASE_FILE);
    printf("     -I      Ignore input ad number. Generate next in sequence.\n");
    printf("\nParameters can also be concatenated, as in INFIBIN -AI\n");
}

void open_input(void)
{
    switch (file_type) {
    case TYPE_ASCII:
        if ((input = fopen(ASCII_FILE, "rt")) == NULL) {
            printf("CANNOT OPEN INPUT FILE \"%s\"", ASCII_FILE);
            exit(0);
        }
        break;
    }
}

void close_input(void)
{
    switch (file_type) {
    case TYPE_ASCII:
        fclose(input);
        break;
    }
}

int read_ad(void)
{
    int found = 0;
    memset(&ad, 0, sizeof(ad));
    switch (file_type) {
    case TYPE_ASCII:
        found = read_ascii_ad();
        break;
    }
    return found;
}

int read_ascii_ad(void)
{
    int last;
    char attached;
    char exempt;
    char date[10];
    char id[12];
    char stored[16];
    char name[16];
    char description[80];
    int number;
    char *p;

    if (fgets(line, sizeof(line), input) != NULL) {
        line_number++;
        if (sscanf(line, "%s %s %c %c", id, date, &attached, &exempt) != 4) {
            printf("Format error on line %d. Header data expected\n", line_number);
            printf("Input line: %s\n", line);
            return 0;
        }
        ad.id = atol(id);
        if (ad.id == 0) {
            printf("Format error on line %d. Ad number invalid\n", line_number);
            printf("Input line: %s\n", line);
            return 0;
        }
        if ((number = dcdate(date)) == -1)
            printf("Warning on line %d. %s is an invalid date\n", line_number, date);
        else
            ad.date = number;
        if (attached == 'Y' || attached == 'T')
            ad.flags |= AD_ATTACHMENT;
        if (exempt == 'Y' || exempt == 'T')
            ad.flags |= AD_EXEMPT;
        p = line + 22;
        if (sscanf(p, "%d %d %d %d %d %d %d", &ad.topic[0], &ad.topic[1], &ad.topic[2], &ad.topic[3], &ad.topic[4],
                &ad.topic[5], &ad.topic[6]) != 7) {
            printf("Format error on line %d. Header data has bad keys\n", line_number);
            printf("Input line: %s\n", line);
            return 0;
        }
        p = line + 43;
        if (p[last = strlen(p) - 1] == '\n')
            p[last] = '\0';
        strcpy(ad.author, p);
        if (ad.author[0] == '\0') {
            printf("Format error on line %d. No advertiser userid found\n", line_number);
            printf("Input line: %s\n", line);
            return 0;
        }
        line_number++;
        if (fgets(line, sizeof(line), input) == NULL) {
            printf("Format error on line %d. Topic data expected\n", line_number);
            printf("Found: (Unexpected end of file)\n");
            return 0;
        }
        if (line[last = strlen(line) - 1] == '\n')
            line[last] = '\0';
        strcpy(ad.subject, line);
        while (fgets(line, sizeof(line), input) != NULL && line[0] != '\024') {
            line_number++;
            if (sameto("@file=", line)) {
                strupr(line);
                memset(stored, 0, 13);
                memset(description, 0, 80);
                sscanf(line, "@FILE=%[^,],%[^\n]s", stored, description);
                strcpy(name, stored);
                save_attachment(ad.id, stored, name, description);
            }
            else {
                strcat(ad.text, line);
            }
        }
        return 1;
    }
    return 0;
}

/* never written */
void open_dbase(void)
{
}

/* never written */
void close_dbase(void)
{
}

void line_feeds_to_returns(void)
{
    char *p = ad.text;
    while (*p != '\0') {
        if (*p == '\n')
            *p = '\r';
        p++;
    }
}

void show_ad(void)
{
    int i;
    printf("%8.8s %8.8s %c %c", l2as(ad.id), ncdate(ad.date), ad.flags & AD_ATTACHMENT ? 'Y' : 'N',
            ad.flags & AD_EXEMPT ? 'Y' : 'N');
    for (i = 0; i < TOPIC_DEPTH; i++)
        printf(" %2d", ad.topic[i]);
    printf(" %s", ad.author);
    printf("\n");
    printf("Topic: %s\n", ad.subject);
    printf("Text:\n");
    printf("%s\n", ad.text);
}

void store_ad(void)
{
    if (next_in_sequence)
        ad.id = ++highest_id;
    ad.mark = '\r';
    dfaInsertV(&ad, strlen(ad.text) + 133);
}

void save_attachment(long ad_id, char *stored, char *name, char *description)
{
    AttachmentRecord attachment;
    dfaSetBlk(attachment_db);
    attachment.ad_id = ad_id;
    stzcpy(attachment.name, stored, sizeof(attachment.name));
    if (dfaAcqEQ(&attachment, &attachment, 1)) {
        stzcpy(attachment.stored, name, sizeof(attachment.stored));
        stzcpy(attachment.description, description, sizeof(attachment.description));
        dfaUpdate(&attachment);
    }
    else {
        stzcpy(attachment.stored, name, sizeof(attachment.stored));
        stzcpy(attachment.description, description, sizeof(attachment.description));
        dfaInsert(&attachment);
    }
    dfaRstBlk();
}

#include "IBTEXT.C"
