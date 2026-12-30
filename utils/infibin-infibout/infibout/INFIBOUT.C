/* INFIBOUT.C: InfiBase export utility, INFIBOUT.EXE (Worldgroup NT).
 *
 * Writes the ads in INFIB.DAT to INFIBASE.OUT. */
#include "gcomm.h"
#include "excphand.h"
#include "IBASE.H"

#define VERSION    "2.0"
#define ASCII_FILE "INFIBASE.OUT"
#define DBASE_FILE "INFIBASE.DBF"

void show_usage(void);
void open_output(void);
void close_output(void);
void write_ad(void);
void write_ascii_ad(void);
void open_dbase(void);
void close_dbase(void);
void returns_to_line_feeds(void);

int unused_0 = 0;

char unused_1[24];
DFAFILE *ad_db;
char unused_2[116];
AdRecord ad;
FILE *output;
int file_type;

int main(int argc, char *argv[])
{
    unsigned char count;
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
    printf("INFIBASE Export Utility.  Version %s\n", VERSION);
    printf("(C) Copyright 1994, InfiNetwork.\n\n");
    open_output();
    ad_db = dfaOpen("INFIB.DAT", sizeof(AdRecord), NULL);
    dfaSetBlk(ad_db);
    if (dfaQueryLO(0)) {
        do {
            printf("processing record %d\r", count + 1);
            dfaAbsRec(&ad, 0);
            returns_to_line_feeds();
            write_ad();
            count++;
        } while (dfaQueryNX());
    }
    dfaClose(ad_db);
    close_output();
    printf("%d records processed.\n", count);
    clsvid();
    return 0;
EXCEPT
    return 1;
}

void show_usage(void)
{
    printf("\nThis program is executed with the following command line\n");
    printf("\n     INFIBOUT <parameters>\n");
    printf("\nThese parameters determine the export file type\n");
    printf("     -A      ASCII file\n");
    printf("             The output filename is %s\n", ASCII_FILE);
    printf("     -D      DBase compatible file\n");
    printf("             The output filename is %s\n", DBASE_FILE);
}

void open_output(void)
{
    switch (file_type) {
    case TYPE_ASCII:
        if ((output = fopen(ASCII_FILE, "wt")) == NULL) {
            printf("CANNOT OPEN OUTPUT FILE \"%s\"", ASCII_FILE);
            exit(0);
        }
        break;
    }
}

void close_output(void)
{
    switch (file_type) {
    case TYPE_ASCII:
        fclose(output);
        break;
    }
}

void write_ad(void)
{
    switch (file_type) {
    case TYPE_ASCII:
        write_ascii_ad();
        break;
    }
}

void write_ascii_ad(void)
{
    int i;
    char unused[16];
    fprintf(output, "%8.8s %8.8s %c %c", l2as(ad.id), ncdate(ad.date), ad.flags & AD_ATTACHMENT ? 'Y' : 'N',
            ad.flags & AD_EXEMPT ? 'Y' : 'N');
    for (i = 0; i < TOPIC_DEPTH; i++)
        fprintf(output, " %2d", ad.topic[i]);
    fprintf(output, " %s", ad.author);
    fprintf(output, "\n");
    fprintf(output, "%s\n", ad.subject);
    fprintf(output, "%s\n", ad.text);
    fprintf(output, "%c\n", '\024');
}

/* never written */
void open_dbase(void)
{
}

/* never written */
void close_dbase(void)
{
}

void returns_to_line_feeds(void)
{
    char *p = ad.text;
    while (*p != '\0') {
        if (*p == '\r')
            *p = '\n';
        p++;
    }
}
