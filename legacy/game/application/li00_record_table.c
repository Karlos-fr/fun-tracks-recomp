typedef unsigned long uint32_t;
typedef long int32_t;
typedef unsigned char uint8_t;
typedef unsigned long FtAddress32;
typedef unsigned long uintptr_t;

#define FT_LI_CHUNK_END 0x7878696Cu
#define FT_LI00_CHUNK 0x3030696Cu
#define FT_LI01_CHUNK 0x3130696Cu

typedef struct FtLiChunkHeader {
    uint32_t tag;
    int32_t payload_size;
    uint8_t payload[1];
} FtLiChunkHeader;

typedef struct FtLi00Record {
    FtAddress32 li00_payload;
    FtAddress32 li01_payload;
    int32_t li01_word_count;
} FtLi00Record;




extern FtAddress32 g_app_li00_record_table;
#define FT_LI00_RECORD_TABLE g_app_li00_record_table

/* Non-emitted MSVC 4.2 context; original source context is unknown. */
static __inline long FtSibContext(long p0, long p1, long p2, long p3, long p4, long p5, long p6, long p7, long p8) { return p0; }


/* Origine : 0x004C4C50 g_FtLi00RecordTable. */
FtAddress32 g_app_li00_record_table;

typedef char FtLi00RecordSizeCheck[(sizeof(FtLi00Record) == 12) ? 1 : -1];
