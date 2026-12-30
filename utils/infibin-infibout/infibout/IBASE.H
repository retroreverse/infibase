/* IBASE.H: records of InfiBase, as INFIBOUT.C needs them (the same as in ../infibin/IBASE.H).
 *
 * The names are ours. */
#ifndef IBASE_H
#define IBASE_H

#define TOPIC_DEPTH    7            /* levels of the topic tree */
#define UIDSIZ         31           /* a User-ID and the 0 */
#define SUBJECT_SIZE   65
#define LINE_SIZE      120
#define TEXT_SIZE      16384

/* AdRecord.flags */
#define AD_EXEMPT      1            /* the clean-up at midnight keeps it */
#define AD_ATTACHMENT  2

/* file_type */
#define TYPE_DBASE     1            /* announced, never written */
#define TYPE_ASCII     2

typedef struct {                    /* INFIB.DAT */
/* 00 */ long id;
/* 04 */ SHORT topic[TOPIC_DEPTH];
/* 12 */ char subject[SUBJECT_SIZE];
/* 53 */ char author[UIDSIZ];
/* 72 */ USHORT date;
/* 74 */ SHORT flags;
/* 76 */ char attachment[13];
/* 83 */ char mark;                 /*   a return: the text begins on a new line */
/* 84 */ char text[TEXT_SIZE+16];
} AdRecord;

typedef struct {                    /* INFIBATT.DAT, 116 bytes */
/* 00 */ long ad_id;
/* 04 */ char name[13];             /*   as the user called it */
/* 11 */ char stored[13];           /*   as it is on the disk */
/* 1e */ char description[65];
/* 5f */ char unused[20];
} AttachmentRecord;

#endif
