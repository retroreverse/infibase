/* ACTVCODE.C: the vendor's activation check, the same source in all of its modules.
 * The table below is the vendor's own; do not publish this file. */
#include "gcomm.h"
#include "majorbbs.h"
#ifdef GCWINNT
#include "gcspsrv.h"
#endif
#include "infib.h"

ActivationRecord activation_records[21] = {
        {"INFBB", "Big Brother",
                {"E36984K9AI", "S9R4G1UA85", "475F7UA68P", "1A3D4G6H7J", "735H8D31S9", "7EI2C8B5TK", "8T6N3LJH42",
                        "86TE35HU53", "8L9J8F4D1A", "AEI7O3U135"}},
        {"INFBG", "Bingo",
                {"FG73K4K3AH", "H942GMPA45", "27TK7SA63P", "3K2K4B6H5J", "52KH8A3RS9", "3LM2C8G5TJ", "4T3NJLKQ42",
                        "Q6ZE75EUT3", "TL9E8N4C7A", "7ES7W3UP35"}},
        {"INFCT", "Cybertank",
                {"B4HG3Y6VK2", "J84527HWY9", "T8LHK59PE7", "274P7I5W2J", "8B0FN5Y423", "2GB5J9M028", "T7YKD747KA",
                        "K499JV3K72", "74XZ76KPA4", "B62K4J1AWU"}},
        {"INFDOC", "The Doctor",
                {"A4KP5R5WH2", "K6564S3P71", "M769P4E547", "T53E6D2MGL", "9B3MEG6DF3", "T3M5K732E8", "6K48G73MEB",
                        "345KNT3LN1", "74KP529BA2", "H8T47T2BC9"}},
        {"INFFM", "Form Manager",
                {"7485K34E9P", "849PLE7345", "KF8345FSDA", "38D4D37STP", "STR83561NL", "EGBDF23458", "FINE31485W",
                        "IF7343S2RS", "2S6T8R3NG4", "63TE94M5N6"}},
        {"INFFS", "Flower Shop",
                {"925EM355GB", "6TB374MPYX", "BP268Z3ST7", "S5TYLK275P", "KDQ3D6UH22", "J55FL8W2MB", "KB5DJI6ECT",
                        "7W486ESJTP", "T5FG3JD2W7", "65KL48K6TS"}},
        {"INFIB", "Infibase",
                {"43J21KBEST", "S8T5R9N2G1", "8S2T4R3N9G", "T3JSE2781Q", "HL6F48VY35", "J16F59R3N4", "KB5E3J9EW2",
                        "2X395D7KSA", "L2G15KW1R2", "95KE31S754"}},
        {"INFMJ", "Major Jail",
                {"34TS2lGEST", "P6T3R5N3GH", "6S3THR2N9G", "P6JSJ2761A", "K28F48YY35", "L37H59R2K4", "JE5EKJNE52",
                        "4H93JDYLSA", "5KTR5K8122", "5HK23167T4"}},
        {"INFMP", "Multimedia Pager",
                {"43TR5HUE9T", "5637MKN2GG", "G53QHD2C7K", "K3J5JH74RA", "PB8547WY32", "248DB9T274", "37FJEXLE62",
                        "4FXCSTHLKA", "2K4FGKY8H3", "2H3R3FG7LU"}},
        {"INFRM", "Ringmasters",
                {"2HJ73KE3BY", "XBF7JGX5A5", "S3T1T93CLK", "E4621DLE2F", "53YW8CE4LG", "GL3P7MD49J", "D9LM362BKJ",
                        "BW4G28BHEW", "K3264J8BA5", "L54FK74823"}},
        {"INFUC", "User Commissions",
                {"4HJ15KG3B2", "SC4193CLA5", "T6S3793BGC", "E3471FTS2S", "535678453G", "EF245LD59I", "T1437PRNTL",
                        "ASD372D9ES", "921LFK53A1", "F74RG42E37"}},
        {"INFWW", "Who's Who",
                {"4HJ13KG5C7", "9R7UI2LE42", "T6S5W42CMD", "Q3852GSI3S", "53R956W7UG", "7RK249F13G", "FM2Q8LD59I",
                        "C0LN287ATJ", "ASDF37DIEW", "Y74RG74D28"}},
        {"JABFF", "Food Fight",
                {"M62DKMQ22F", "8MDAWJ6ECW", "3W294D7JWE", "EFG9HJD6W1", "J42F3KR6BS", "WQ78E47S4B", "B2J4T8N3LT",
                        "T6S4F2J9K2", "2KP2VT5A32", "PB83J5FWTS"}},
        {"JABGF", "Gun Fighter",
                {"I73FJPQ45G", "GH39WH2E4H", "4GP3H97A52", "63KW34TMKP", "PLE876C3B5", "M8LT27QJWI", "RE2Q6L9543",
                        "5K4MI62L2R", "X54YQEK837", "82K48MA4SD"}},
        {"JABTT", "Trivia",
                {"K82ETSM23G", "B537SR3FKD", "D8A24STKL7", "3KP8QK278J", "LTP5942CG3", "ZTL39D863G", "L5SK87353Y",
                        "3R7929K3SA", "AB4FES6729", "2347GU6MNA"}},
        {"PALCE", "Socrates",
                {"7463k269FG", "GTRK42P964", "9HTW25PKSB", "A5PY734HBK", "DJ592KFGPQ", "XTS482HGK9", "EH47KCD82Z",
                        "ZW3852KLBS", "59HK2DT5L2", "B6H7K9L36P"}},
        {"PALDV", "Document Viewer",
                {"6394L25F6J", "763FAU6254", "JG7434KTDB", "47E3F28PRC", "CAB72639ML", "FHCEK36958", "GJMF92475W",
                        "KSRT73G9RS", "3YCBDK3NL2", "52STG3N8P6"}},
        {"PALFM", "Form Manager",
                {"7485K34E9P", "849PLE7345", "KF8345FSDA", "38D4D37STP", "STR83561NL", "EGBDF23458", "FINE31485W",
                        "IF7343S2RS", "2S6T8R3NG4", "63TE94M5N6"}},
        {"PALOP", "Online Publisher",
                {"KLT74D238G", "JW53MC843K", "L4DST38237", "JULIET0914", "PAUL121694", "ER96I2C784", "LU3D9A7H83",
                        "K7G5F3S6B9", "3S5F8CNM62", "DYNR27GAPD"}},
        {"PALPB", "PowerBase",
                {"8572YRT3DA", "AD37HCE662", "LG5F3PT28B", "SZ45Y7T9P2", "3T8J5F3S7K", "T4K37G5YAS", "T9M7C4B2A8",
                        "2R5HM87H3S", "T3R4J7S2M3", "7K5G8SL4A2"}},
        {"UTSNM", "Gas Nominations",
                {"G632T5N15G", "T542SR8F3K", "95R2KST347", "3KJ82R4685", "S4N56324C3", "T5L39DJ63S", "E87K424S31",
                        "GR5964D23R", "7325EJ5426", "632YG36RND"}}};
#ifdef GCWINNT
char decoded_activation[9];
ActivationRecord empty_record;
ActivationRecord *found_record;
#else
char decoded_activation[9] = {0};
ActivationRecord empty_record = {0};
ActivationRecord *found_record = 0;
#endif

#ifdef GCWINNT
/* 409534 */
#else
/* 3:0000 */
#endif
int check_activation(char *name, char *password)
{
#ifdef GCWINNT
    if ((found_record = find_activation(name, activation_records, 21)) != 0) {
        if (strnicmp(password, decode_activation(found_record, (unsigned char *)bturno), 8) == 0)
            return 1;
        return 0;
    }
#else
    if ((found_record = find_activation(name, activation_records, 21)) != 0 &&
            strnicmp(password, decode_activation(found_record, (unsigned char *)bturno), 8) == 0)
        return 1;
#endif
    return 0;
}

#ifdef GCWINNT
/* 409587 */
#else
/* 3:0062 */
#endif
char *decode_activation(ActivationRecord *record, unsigned char *key)
{
    int digit;
    int row;
    int i;
    row = key[7] - '0';
    for (i = 0; i < 8; ++i) {
        digit = key[i] - '0';
        decoded_activation[i] = record->matrix[row][digit];
    }
    decoded_activation[8] = 0;
    return decoded_activation;
}

#ifdef GCWINNT
/* 4095cb */
#else
/* 3:00BC */
#endif
ActivationRecord *find_activation(char *name, ActivationRecord *records, int count)
{
    int order;
    ActivationRecord *low;
    ActivationRecord *middle;
    ActivationRecord *high;
    low = records;
    high = records + (count - 1);
    while (low <= high) {
        middle = low + (high - low) / 2;
        if ((order = strcmp(name, middle->name)) < 0) {
            if (middle == low)
                break;
            high = middle - 1;
        }
        else if (order > 0) {
            if (middle == high)
                break;
            low = middle + 1;
        }
        else
            return middle;
    }
    return 0;
}
