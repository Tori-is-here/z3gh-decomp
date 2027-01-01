/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdSj SfdSj;
typedef struct SfdSjChunk {
    char *data;
    int len;
} SfdSjChunk;
typedef struct SfdSjVtbl {
    void *queryInterface;
    void *addRef;
    void *release;
    void (*destroy)(SfdSj *sj);
    int (*getUuid)(SfdSj *sj);
    void (*reset)(SfdSj *sj);
    void (*getChunk)(SfdSj *sj, int id, int n, SfdSjChunk *ck);
    void (*ungetChunk)(SfdSj *sj, int id, SfdSjChunk *ck);
    void (*putChunk)(SfdSj *sj, int id, SfdSjChunk *ck);
    int (*getNumData)(SfdSj *sj, int id);
} SfdSjVtbl;
struct SfdSj {
    SfdSjVtbl *vtbl;
};
struct SfdSj;
struct SfdRecSlot;
struct SfdRec;
struct SfdMpvCond;
struct SfdPlanes;
struct SfdFrameInfo;
struct SfdPly;
struct SfdFrmPara;
typedef int (*SfdTimeFn)(void *sfd, int *time, int *unit);
typedef struct SfdTimeCode {
    int rate;
    int drop;
    int hour;
    int minute;
    int second;
    int frame;
    int add;
    short repeat;
    short field;
} SfdTimeCode;
typedef struct SfdTimeRec {
    int valid;
    SfdTimeCode tc;
    int time;
    int unit;
} SfdTimeRec;
typedef struct SfdTst {
    int tstflg;
    unsigned int pastat;
    unsigned int adjmode;
    int paused;
    int count;
    int pos;
    int values[60];
    long long master_time;
    long long master_unit;
    long long help_time;
    long long help_unit;
    long long out_time;
    long long out_unit;
    long long tolerance;
    long long tolerance_unit;
    long long excess;
    long long excess_unit;
    long long adj_start;
    long long adj_start_unit;
    long long adj_poff;
    long long adj_poff_unit;
    long long base_hlp;
    long long base_out;
    long long mt_max;
    int adj_limit;
    int adj_front;
    int adj_rear;
    int resethist;
    int excesserr;
    int movave_1st;
    int movave_2nd;
    int diff_l_max;
    int diff_l_min;
    int diff_a_max;
    int diff_a_min;
    int pad444;
} SfdTst;
typedef struct SfdSyncTally {
    int total;
    int count;
    int history[32];
} SfdSyncTally;
typedef struct SfdSyncQueue {
    int last;
    int samples;
    int wr;
    int rd;
    int items[32];
} SfdSyncQueue;
typedef struct SfdFieldEntry {
    short repeat;
    unsigned short total;
} SfdFieldEntry;
typedef struct SfdPtsm {
    int mgr;
    int rsv[2];
} SfdPtsm;
typedef struct SfdHdrAudio {
    int codec;
    int nch;
    int bps;
    int sfreq;
} SfdHdrAudio;
typedef struct SfdHdrMux {
    int kind[4];
    int numFrm;
    int totalTime;
    int timeUnit;
} SfdHdrMux;
typedef struct SfdHdrVideo {
    int codec;
    int bitRate;
    int width;
    int height;
    int frameRate;
    int avail;
    int picType;
    int profile;
    int flag0;
    int flag4;
    int chroma;
    int zFirst;
    int zSecond;
} SfdHdrVideo;
typedef struct SfdHdrInf {
    int valid;
    int verMajor;
    int verMinor;
    int muxRate;
    int bitRate;
    int sysType;
    int numStm;
    int totalSize;
    SfdHdrMux mux;
    int adxStm;
    int prv2Stm;
    int audioStm;
    int videoStm;
    SfdHdrAudio audio;
    SfdHdrVideo video;
    int size;
    char data[2048];
} SfdHdrInf;
typedef struct SfdMvInf {
    int width;
    int height;
    int mbWidth;
    int mbHeight;
    int bitRate;
    int frameRate;
    int muxRate;
    int fixedFlag;
    int vbvSize;
    int audioBound;
    int videoBound;
    int privateBound;
    int f48[4];
} SfdMvInf;
typedef struct SfdPlyInf {
    int numTotalDec;
    int numSkip;
    int rsv[2];
    int numSkipEmptyB;
    int numSkipEmptyP;
    int frmOut;
    int bpaActive;
    int noSupply;
    int vidShort;
    int noFreeFrm;
    int lockCnt;
    int sysFlow[2];
    int sysByte[2];
    int sysSkip[2];
    int vidFlow[2];
    int vidByte[2];
    int vidSkip[2];
    int audInWr[2];
    int audInRd[2];
    int audByte[2];
    int audSjWr[2];
    int audSjRd[2];
    int audSjRsv[2];
    int f144[4];
} SfdPlyInf;
typedef void (*SfdErrFn)(void *obj, int code);
typedef struct SfdErrInf {
    SfdErrFn func;
    void *obj;
    int code;
    int errcnt;
    int rcvcnt;
} SfdErrInf;
typedef int (*SfdExtClockFn)(int ctx, int *time, int *unit);
typedef int (*SfdIsSkipFn)(void *sfd, int type, int time, int unit);
typedef struct SfdTim {
    SfdTimeFn timefn[6];
    SfdIsSkipFn isSkipFn;
    SfdTimeCode tc;
    SfdTimeRec state;
    SfdTimeRec best;
    SfdTimeRec tot;
    SfdTimeRec cur;
    SfdTimeRec latest;
    SfdTimeRec vofst;
    int astart_smpl;
    int astart_sfreq;
    int pad332;
    long long baseTime;
    long long ofsTime;
    int concat_frmcnt;
    SfdSyncTally tally;
    SfdSyncQueue queue;
    int base;
    int base_frames;
    int dec_time;
    int dec_unit;
    int cached_pos;
    int cached_rate;
    int last;
    int estimate;
    int largest;
    int smallest;
    int usr_frm_sync;
    int stream_pos;
    int speed;
    int disp_sync_cnt;
    int disp_sync_time;
    int disp_sync_unit;
    int sync_count;
    float sync_pending;
    int sync_last;
    float sync_time;
    int count;
    int chg_base;
    SfdExtClockFn clock_get;
    int clock_last;
    int decoded_pos;
    int rate;
    int clock_wrap;
    int clock_ctx;
    int pad748;
    SfdTst tst;
    SfdFieldEntry fields[64];
    SfdPtsm ptsm;
    char pad1468[4];
} SfdTim;
enum {
    SFD_COND_VIDEO = 5,
    SFD_COND_AUDIO = 6,
    SFD_COND_KEEPSUP = 8,
    SFD_COND_SYNCMODE = 15,
    SFD_COND_ETIME = 20,
    SFD_COND_ETUNIT = 21,
    SFD_COND_LNKSTM = 49,
    SFD_COND_SUPPLY_END = 56,
    SFD_COND_DECODE_END = 57,
    SFD_COND_DEMUX_SPLIT = 59,
    SFD_COND_VIDEO_AUTO_OFF = 79,
    SFD_COND_AUDIO_AUTO_OFF = 80,
    SFD_COND_SYSHD_FN = 85,
    SFD_COND_SYSHD_FN_OBJ = 86,
    SFD_COND_NUM = 100
};
typedef enum SfdBufFmt { SFD_BUFFMT_0 = 0 } SfdBufFmt;
typedef enum SfdBufId { SFD_BUF_NONE = 8 } SfdBufId;
typedef struct SfdCrePrm {
    struct SfdTrnConfig *trnConfig;
    char *bufWork;
    int bufSize[8];
    int unit;
    int nfrm;
    int width;
    int height;
    SfdBufFmt bufFmt;
    char *work;
    unsigned int workSize;
} SfdCrePrm;
typedef struct SfdItem {
    int pos[2];
    unsigned int addr;
    unsigned int size;
} SfdItem;
typedef struct SfdRing {
    SfdItem *items;
    int size;
    int count;
    int wr;
    int rd;
} SfdRing;
typedef struct SfdBufInf {
    char *data;
    struct SfdSj *sj;
    char *buf;
    int size;
    int xsize;
    char *p0;
} SfdBufInf;
typedef struct SfdBufCur {
    char *pos;
    int len;
} SfdBufCur;
typedef struct SfdBufDlm {
    char *pos;
    char *end;
} SfdBufDlm;
typedef struct SfdBufRing {
    SfdBufInf sup;
    SfdBufDlm dlm;
    int wtot;
    int rtot;
    SfdRing ptsque;
} SfdBufRing;
typedef struct SfdBufAring {
    SfdBufInf sup;
    SfdBufCur ch1;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
} SfdBufAring;
typedef struct SfdUoch {
    struct SfdSj *sj;
    void (*begin)(void *hn, int id);
    void (*end)(void *arg, int id);
    void *arg;
} SfdUoch;
typedef struct SfdBufEnt {
    int mode;
    int used;
    int prepFlg;
    int termFlg;
    union {
        SfdBufRing ring;
        SfdBufAring aring;
        SfdBufInf vfrm;
        SfdUoch uoch[3];
    } u;
    int inTr;
    int outTr;
    char pad84[32];
} SfdBufEnt;
typedef int (*SfdTrnFn)();
typedef struct SfdTrnConfig {
    SfdTrnFn *fns[9];
} SfdTrnConfig;
typedef struct SfdMpsPrm {
    void *mps;
    int videoBound;
    int audioBound;
    int pad12;
    long long startPts;
    long long firstPts;
    int nPics;
    int lastVid;
    int lastAud;
    int firstVid;
    int firstAud;
    int videoCh;
    int audioCh;
    int endcode;
    struct SfdSj *object[68];
    int (*stmCb)(void *obj, int arg);
    void *stmCbObj;
    int skip;
} SfdMpsPrm;
typedef struct SfdAdxCfg {
    int bsize;
    int xsize;
    char *buf;
    int maxnch;
    int rsv;
    int worksize;
    char *work;
} SfdAdxCfg;
typedef void (*SfdAdxStep)(struct SfdPly *h, char *buf, int size, int *used);
typedef struct SfdAdxCtx {
    void *adxt;
    void *sj;
    SfdAdxCfg cfg;
    int time;
    int unit;
    int pause;
    int carry;
    int started;
    int pos;
    SfdAdxStep step;
    int noHdr;
    int opt27;
    int total;
    int rsv;
} SfdAdxCtx;
typedef struct SfdAoap {
    int rna;
    void (*setOutPan)(struct SfdPly *h, int ch, int pan);
    int (*getOutPan)(struct SfdPly *h, int ch);
    void (*setOutVol)(struct SfdPly *h, int vol);
    int (*getOutVol)(struct SfdPly *h);
    void (*setSpeed)(struct SfdPly *h, int speed);
} SfdAoap;
typedef struct SfainfOut {
    int kind;
    void *sj;
    void *buf;
    int size;
} SfainfOut;
typedef struct SfainfList {
    int nout;
    SfainfOut out[3];
} SfainfList;
typedef struct SfdTrnSlot {
    int prepFlg;
    int termFlg;
    union {
        void *obj;
        SfdMpsPrm *mps;
        struct SfdMpv *mpv;
        SfdAdxCtx *adxt;
        SfdAoap *aoap;
        SfainfList *uo;
    } hn;
    SfdTrnFn *fns;
    SfdBufId bufIn;
    int bufOut[3];
    int readTot;
    char pad36[32];
} SfdTrnSlot;
typedef struct SfdTsum {
    long long sum;
    long long min;
    long long max;
    int count;
    int pad28;
} SfdTsum;
typedef struct SfdTmrInf {
    SfdTsum tsum[6];
} SfdTmrInf;
typedef enum M2vFrameRate { M2V_FRAME_RATE_FORBIDDEN = 0 } M2vFrameRate;
typedef enum M2vPicType {
    M2V_PICTYPE_I = 1,
    M2V_PICTYPE_P = 2,
    M2V_PICTYPE_B = 3,
    M2V_PICTYPE_D = 4
} M2vPicType;
typedef enum M2vPicStruct {
    M2V_PICSTRUCT_TOP_FIELD = 1,
    M2V_PICSTRUCT_BOTTOM_FIELD = 2,
    M2V_PICSTRUCT_FRAME = 3
} M2vPicStruct;
typedef enum M2vChromaPos { M2V_CHROMAPOS_COSITED = 0, M2V_CHROMAPOS_CENTRE = 1 } M2vChromaPos;
typedef struct M2vPicAtr {
    int horizontal_size;
    int vertical_size;
    int mb_width;
    int mb_height;
    M2vFrameRate frame_rate_code;
    int temporal_reference;
    M2vPicType picture_coding_type;
    int drop_frame_flag;
    int time_code_hours;
    int time_code_minutes;
    int time_code_seconds;
    int time_code_pictures;
    int gsc_count;
    int shc_count;
    M2vPicStruct picture_structure;
    int chroma_format;
    M2vChromaPos chroma_pos_h;
    int chroma_pos_v;
    int bit_rate;
    int vbv_buffer_size;
    unsigned short display_horizontal_size;
    unsigned short display_vertical_size;
    unsigned char field_count;
    unsigned char progressive_frame;
    unsigned char top_field_first;
    signed char repeat_first_field;
    signed char second_field;
    unsigned char aspect_ratio_information;
    unsigned char constrained_parameters_flag;
    unsigned char frame_rate_extension_n;
    unsigned char frame_rate_extension_d;
    unsigned char profile_and_level_indication;
    unsigned char progressive_sequence;
    unsigned char low_delay;
    unsigned char video_format;
    unsigned char colour_description;
    unsigned char colour_primaries;
    unsigned char transfer_characteristics;
    unsigned char matrix_coefficients;
    char pad101[27];
} M2vPicAtr;
typedef struct sceIpuDmaEnv {
    unsigned int d4madr;
    unsigned int d4tadr;
    unsigned int d4qwc;
    unsigned int d4chcr;
    unsigned int d3madr;
    unsigned int d3qwc;
    unsigned int d3chcr;
    unsigned int ipubp;
    unsigned int ipuctrl;
} sceIpuDmaEnv;
typedef struct sceMpeg {
    int width;
    int height;
    int frameCount;
    long pts;
    long dts;
    unsigned long flags;
    long pts2nd;
    long dts2nd;
    unsigned long flags2nd;
    struct _sceMpegDecoder *sys;
} sceMpeg;
typedef enum {
    sceMpegCbError,
    sceMpegCbNodata,
    sceMpegCbStopDMA,
    sceMpegCbRestartDMA,
    sceMpegCbBackground,
    sceMpegCbTimeStamp,
    sceMpegCbStr,
    sceMpegCbNum
} sceMpegCbType;
typedef struct {
    sceMpegCbType type;
    char *errMessage;
} sceMpegCbDataError;
typedef struct {
    sceMpegCbType type;
    long pts;
    long dts;
} sceMpegCbDataTimeStamp;
typedef struct {
    sceMpegCbType type;
    unsigned char *header;
    unsigned char *data;
    unsigned int len;
    long pts;
    long dts;
} sceMpegCbDataStr;
typedef union {
    sceMpegCbType type;
    sceMpegCbDataError error;
    sceMpegCbDataTimeStamp ts;
    sceMpegCbDataStr str;
} sceMpegCbData;
typedef int (*sceMpegCallback)(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);
typedef struct {
    sceMpegCallback func;
    void *data;
    void *gp;
} _sceMpegCallbackSlot;
typedef struct {
    char *start;
    int size;
    char *cur;
    char *dynamic;
} _sceMpegAlalc;
typedef struct {
    char *base;
    int width;
    int height;
    int mb_width;
    int mb_height;
    int pad_20;
    long pts;
    long dts;
    int decoded;
    int picture_coding_type;
    int picture_structure;
    int progressive_sequence;
    int progressive_frame;
    int top_field_first;
    int repeat_first_field;
    int center_offsets[6];
    int disp_width;
    int disp_height;
} _sceMpegPicture;
typedef struct {
    _sceMpegPicture *ref_image;
    _sceMpegPicture *prev_image;
    _sceMpegPicture *decode;
    _sceMpegPicture *image;
} _sceMpegPictureSlot;
typedef struct {
    short *dst;
    int column;
    int rows;
    int rows_below;
    int pitch;
    unsigned char *left;
    unsigned char *right;
} _sceMpegMcFetch;
typedef void (*_sceMpegMcKernel)(_sceMpegMcFetch *fetch);
typedef struct {
    unsigned int src;
    unsigned int dst;
    unsigned char *block[4];
    unsigned char *block_right[4];
    _sceMpegMcKernel luma_kernel[4];
    _sceMpegMcKernel chroma_kernel[4];
    _sceMpegMcFetch luma[4];
    _sceMpegMcFetch chroma[4];
    char *dest;
    int pred_count;
    int intra;
    int skipped;
    int predicted;
    int empty;
} _sceMpegSprBuffer;
typedef struct _sceMpegDecoder {
    int is_end;
    int ref_count;
    int seq_state;
    _sceMpegCallbackSlot callbacks[sceMpegCbNum];
    char *spare_buffer;
    int spare;
    sceIpuDmaEnv ipu_dma_env;
    int has_pts_gap;
    long pts_gap;
    int last_pts;
    int pad_156;
    long field_count;
    int half_field;
    int ni;
    int np;
    int nb;
    int count_i;
    int count_p;
    int count_b;
    int first_frame_no;
    int rgb32;
    int center_offsets[6];
    int disp_width;
    int disp_height;
    int first_picture_structure;
    unsigned int image_buff;
    int image_width;
    int image_height;
    int image_size;
    int set_broken_link;
    int pad_260;
    long ptm;
    int ptm_state;
    char *frame_buffers[3];
    _sceMpegAlalc alalc;
    int frame_no;
    int error;
    int second_field;
    int h_size;
    int v_size;
    int mb_width;
    int mb_height;
    int bit_rate;
    int vbv_buffer_size;
    int progressive_sequence;
    int chroma_format;
    int matrix_coefficients;
    int display_h_size;
    int display_v_size;
    int picture_coding_type;
    int full_pel_forward_vector;
    int forward_f_code;
    int full_pel_backward_vector;
    int backward_f_code;
    int f_code[2][2];
    int picture_structure;
    int top_field_first;
    int frame_pred_frame_dct;
    int concealment_motion_vectors;
    int repeat_first_field;
    int progressive_frame;
    int frame_center_horizontal_offset[3];
    int frame_center_vertical_offset[3];
    int closed_gop;
    int broken_link;
    int temporal_order;
    int dc_reset;
    int quantiser_scale_code;
    _sceMpegPictureSlot slots[3];
    _sceMpegPicture pictures[9];
    _sceMpegSprBuffer spr[2];
    int mb_buffer;
    int mb_count;
    int ipu_cmd_pending;
    unsigned int mc_work;
    int stopped;
    int pad_2108;
    long pts;
    long dts;
    unsigned int bits;
    int bit_count;
    int load_intra_quantiser_matrix;
    int load_non_intra_quantiser_matrix;
    int mpeg2;
    int temporal_base;
    int temporal_max;
    int gop_started;
    sceMpeg *mp;
    char pad_2164[12];
    unsigned long long ipu_tags[260];
    int abort;
    char pad_4260[28];
} _sceMpegDecoder;
typedef struct SfdPlanes {
    char *luma;
    char *chroma;
    char *base;
    short chromaStride;
    short lumaStride;
} SfdPlanes;
typedef struct SfdFrmPara {
    SfdPlanes ref[2];
    char *dst;
    M2vPicAtr *pic;
    int errcnt;
    int rcvcnt;
} SfdFrmPara;
typedef struct SfdUserData {
    char data[512];
    int size;
} SfdUserData;
typedef struct SfdRecVideo {
    int valid;
    int time;
    int unit;
    SfdTimeRec stamp;
    SfdUserData user;
} SfdRecVideo;
typedef struct SfdSlot {
    int state;
    int refs;
    void *buf;
    SfdTimeRec stamp;
    int ftime;
    int tunit;
    int errcnt;
    int rcvcnt;
    int concat_cnt;
    int time_per_file;
    int cat_time;
    SfdSjChunk *blob;
    M2vPicAtr info;
    long long pts;
    int frmcnt;
    int pad228;
} SfdSlot;
typedef struct SfdBufPool {
    char *base;
    int count;
    int size;
    SfdSjChunk slot[18];
} SfdBufPool;
typedef struct SfdMpvCond {
    int rfb_width;
    int rfb_height;
    int max_width;
    int max_height;
    char *rfb_adr;
    int frm_width;
    int frm_height;
    int count;
    char *ta_adr;
} SfdMpvCond;
typedef struct SfdMpvWorkBufs {
    int w[2];
} SfdMpvWorkBufs;
typedef struct SfdMpvFrameBufs {
    int w[16];
} SfdMpvFrameBufs;
typedef struct SfdIpuEntry {
    long long pts;
    long long dts;
    int pos;
    int len;
} SfdIpuEntry;
typedef struct SfdDmaTag {
    long long tag;
    long long pad;
} SfdDmaTag;
typedef struct SfdIpuStream {
    void *base;
    SfdDmaTag *uncached;
    int sectors;
    int headSct;
    int queuedSct;
    int restBytes;
    int bytes;
    unsigned int r28;
    unsigned int r32;
    unsigned int r36;
    unsigned int r40;
    unsigned int r44;
    unsigned int r48;
    unsigned int r52;
    unsigned int r56;
    unsigned int r60;
    int sema;
    int active;
    long long totalBytes;
    SfdIpuEntry *entries;
    int entryCount;
    int tsCount;
    int tsWrite;
} SfdIpuStream;
typedef struct SfdIpuCtl {
    int enabled;
    int pscNext;
    int pscFound;
    int pscCount;
    char tail0;
    char tail1;
    char tail2;
    char f19;
    int endRequest;
    int endSent;
    int stopped;
    int value;
    int pad36;
    sceMpeg mpeg;
    SfdIpuStream stream;
    sceMpegCbDataError error;
} SfdIpuCtl;
typedef struct SfdPtsComp {
    int tmpref;
    int ofst;
    int max;
    SfdItem ptsent;
} SfdPtsComp;
typedef struct SfdMpv {
    void *handle;
    SfdMpvCond cond;
    SfdMpvWorkBufs work;
    SfdMpvFrameBufs bufs;
    SfdSlot *current;
    unsigned int picstat;
    int dlmmask;
    int termflg;
    int gopstat;
    int nskip;
    int nconcat;
    M2vPicAtr pic;
    int last_ngop;
    int newgop;
    SfdPtsComp ptscomp;
    int refidx_fwd;
    int refidx_bwd;
    SfdPlanes planes[2];
    SfdSlot *first;
    SfdSlot *second;
    SfdSlot *pendfrm;
    int skipret;
    int dlmwait;
    int tmpref_adj;
    int slotCount;
    int pad380;
    SfdSlot slots[15];
    int padSlots[2];
    SfdBufPool pool;
    int pad4252;
    long long pts;
    SfdIpuCtl ipu;
} SfdMpv;
typedef enum SfdPicType { SFD_PICTYPE_I = 1, SFD_PICTYPE_P = 2, SFD_PICTYPE_B = 3 } SfdPicType;
typedef enum SfdChromaPos { SFD_CHROMAPOS_COSITED = 0, SFD_CHROMAPOS_CENTRE = 1 } SfdChromaPos;
typedef struct SfdFrameDetail {
    int strmType;
    char pad76[4];
    long long pts;
    int picture_structure;
    int chroma_format;
    int bit_rate;
    int vbv_buffer_size;
    unsigned short display_horizontal_size;
    unsigned short display_vertical_size;
    signed char progressive_frame;
    signed char top_field_first;
    signed char repeat_first_field;
    unsigned char aspect_ratio_information;
    unsigned char constrained_parameters_flag;
    unsigned char frame_rate_extension_n;
    unsigned char frame_rate_extension_d;
    unsigned char profile_and_level_indication;
    unsigned char progressive_sequence;
    unsigned char low_delay;
    unsigned char video_format;
    unsigned char colour_description;
    unsigned char colour_primaries;
    unsigned char transfer_characteristics;
    unsigned char matrix_coefficients;
    char pad123[5];
} SfdFrameDetail;
typedef struct SfdFrameInfo {
    int width;
    int height;
    int x_mb;
    int y_mb;
    SfdPicType picType;
    int time;
    int unit;
    SfdBufFmt bufFmt;
    void *buf;
    int errcnt;
    int rcvcnt;
    int concat_cnt;
    int time_per_file;
    int cat_time;
    SfdSjChunk *picUsr;
    SfdChromaPos chromaPosH;
    int chromaPosV;
    char pad68[4];
    union {
        SfdFrameDetail detail;
        long long words[7];
    } tail;
} SfdFrameInfo;
typedef struct SfdVfrm {
    int used;
    int f4;
    SfdFrameInfo inf;
} SfdVfrm;
typedef struct SfdPly SfdPly;
typedef struct SfdRec SfdRec;
typedef struct SfdRecSub {
    int rsv;
    int time;
    int unit;
} SfdRecSub;
typedef struct SfdRecSlot {
    SfdRec *rec;
    SfdRecSub sub;
} SfdRecSlot;
typedef struct SfdSysHd {
    char data[2][176];
    int len[2];
} SfdSysHd;
typedef struct SfdRecSys {
    int valid;
    int time;
    int unit;
    int nvid;
    int naud;
    int f20;
    long long scrBase;
    long long ptsMin;
    int stmidVid;
    int stmidAud;
    SfdSysHd syshd;
} SfdRecSys;
typedef struct SfdRecAudio {
    int valid;
    int time;
    int unit;
    int nch;
    int sfreq;
    int nsmpl;
} SfdRecAudio;
struct SfdRec {
    int state;
    int time;
    int unit;
    SfdHdrInf hdrInf;
    SfdRecSys sys;
    char pad2616[152];
    SfdRecVideo video;
    SfdRecAudio audio;
    char pad3364[132];
    int derived;
    int default_value;
    int default_divisor;
    int default_scale;
    int id3512;
    int id3516;
    int delegate;
    int fsize;
    int tottime;
    int tunit;
    int byterate;
    int seekpos;
};
struct SfdPly {
    SfdCrePrm cre;
    int pending;
    int stat;
    int reqStat;
    int pause;
    int pauseCnt;
    char pad88[32];
    SfdHdrInf hdr;
    SfdMvInf mvInf;
    SfdPlyInf plyInf;
    char pad2380[4];
    SfdErrInf err;
    int cond[75];
    int cond2[SFD_COND_NUM];
    SfdTim tim;
    SfdBufEnt buf[8];
    SfdVfrm vfrm[10];
    char padVfrm[112];
    SfdTrnSlot trn[9];
    SfdMpsPrm mps;
    char pad8944[176];
    SfdMpv mpv;
    SfdAdxCtx adxt;
    char pad13680[76];
    SfdAoap aoap;
    char pad13804[4];
    SfainfList uo;
    char pad13860[4];
    SfdRecSlot see;
    SfdTmrInf tmr;
};
SfdSlot *func_00198F40(SfdPly *player);
void func_00199048(SfdSlot *slot);
int func_00197768(SfdPly *player, M2vPicAtr *pic, SfdFrmPara *para, SfdSlot **out)
{
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdPlyInf *decode = &player->plyInf;
    SfdPlanes *planes;
    int columns;
    int rows;
    int lumaBlocks;
    int chromaBlocks;
    int lumaSize;
    int chromaSize;
    if (mpv->pendfrm != 0) {
        *out = mpv->pendfrm;
    } else {
        *out = func_00198F40(player);
        if (*out == 0) {
            decode->noFreeFrm = 1;
            return -1;
        }
    }
    (*out)->info = *pic;
    if (player->cre.bufFmt == 3) {
        if ((pic->picture_coding_type == 1 || pic->picture_coding_type == 2) && mpv->pendfrm == 0) {
            func_00199048(mpv->first);
            mpv->first = mpv->second;
            mpv->second = *out;
        }
        columns = (pic->horizontal_size + 15) / 16;
        lumaBlocks = (columns * 16 + 63) / 64;
        rows = (pic->vertical_size + 15) / 16;
        chromaBlocks = (columns * 8 + 63) / 64;
        lumaSize = (lumaBlocks * rows) << 10;
        chromaSize = (chromaBlocks * rows) << 9;
        para->ref[0].lumaStride = lumaBlocks << 6;
        para->ref[0].chromaStride = chromaBlocks << 6;
        para->ref[0].base = mpv->first->buf;
        para->ref[0].luma = para->ref[0].base + lumaSize;
        para->ref[0].chroma = para->ref[0].luma + chromaSize;
        para->ref[1].lumaStride = lumaBlocks << 6;
        para->ref[1].chromaStride = chromaBlocks << 6;
        para->ref[1].base = mpv->second->buf;
        para->ref[1].luma = para->ref[1].base + lumaSize;
        para->ref[1].chroma = para->ref[1].luma + chromaSize;
    } else {
        if (pic->picture_coding_type == 1 || pic->picture_coding_type == 2) {
            mpv->refidx_fwd ^= 1;
            mpv->refidx_bwd ^= 1;
            mpv->second = *out;
        }
        planes = mpv->planes;
        para->ref[0] = planes[mpv->refidx_fwd];
        para->ref[1] = planes[mpv->refidx_bwd];
    }
    para->dst = (*out)->buf;
    para->pic = &(*out)->info;
    para->errcnt = 0;
    para->rcvcnt = 0;
    decode->noFreeFrm = 0;
    return 0;
}
