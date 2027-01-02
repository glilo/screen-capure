#pragma once
#include <memory>
extern "C" {
#include <libavcodec/avcodec.h>
}

struct PacketDeleter {
    void operator()(AVPacket* p) const { av_packet_free(&p); }
};

using PacketPtr = std::unique_ptr<AVPacket, PacketDeleter>;