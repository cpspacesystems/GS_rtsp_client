#include <stdio.h>
#include <stdlib.h>
#include <libavformat/avformat.h>
#include <libavutil/dict.h>
#include "tism/tism-c/tism.h"


#define URL "www.PLACEHOLDER.com"



int main() {
    // FFMPEG RTSP SETUP
    AVFormatContext *pFormatCtx = NULL;
    AVDictionary *options = NULL;
    const char *url = URL;

    avformat_network_init();

    av_dict_set(&options, "rtsp_transport","udp",0);
    av_dict_set(&options, "buffer_size", "256",0);

    AVFormatContext *pFormatCtx = avformat_alloc_context();
    if (avformat_open_input(&pFormatCtx, url, NULL, &options) != 0) {
        fprintf(stderr, "RTSP Stream could not be opened.\n");
        return -1;
    }

    if (avformat_find_stream_info(pFormatCtx, NULL) < 0) {
        fprintf(stderr, "RTSP stream info could not be found.\n");
        return -1;
    }

    AVPacket rtsp_packet;
    // TISM SETUP

    tism_owned_shared_memory_t rtsp_shm;

    //int read_data;
    TISM_MBIND(tism_create(&rtsp_shm, "cam_rtsp_shm", &rtsp_packet, sizeof(rtsp_packet)));

    AVPacket read_data;
    TISM_MBIND(tism_owned_read(&rtsp_shm,&read_data));

    assert(sizeof(read_data) == 0);

    // main loop
    while (av_read_frame(pFormatCtx, &rtsp_packet) >= 0) {
        //tism code goes here
        AVPacket temp;
        TISM_MBIND(tism_owned_write(&rtsp_shm, &rtsp_packet));
        TISM_MBIND(tism_owned_read(&rtsp_shm,&temp));
        // may fix later but check to ensure packet was read by size
        // would need to check fuether if i can dir
        assert(sizeof(temp) == sizeof(rtsp_packet));


        av_packet_unref(&rtsp_packet);
    }

    //CLEANUP and SHUTDOWN
    avformat_close_input(&pFormatCtx);
    TISM_MBIND(tism_owned_close(&rtsp_shm));
    av_dict_free(&options);
    avformat_close_input(&pFormatCtx);
    avformat_network_deinit();



    return 0;
}
