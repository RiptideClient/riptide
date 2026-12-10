#include <riptide/net/packet.h>
#include <riptide/net/serialized.h>

namespace riptide::net {

Serialized serialize_packet(const HandshakePacket &packet)
{
    Serialized serialized;

    serialized.push_back(packet.length);
    serialized.push_back(packet.id);
    serialized.push_back(std::to_underlying(packet.protocol));
    serialized.push_back(packet.address);
    serialized.push_back(packet.port & 0xff);
    serialized.push_back((packet.port >> 8) & 0xff);
    serialized.push_back(std::to_underlying(packet.next_state));

    return serialized;
}

Serialized serialize_packet(const StatusRequestPacket &packet)
{
    Serialized serialized;

    serialized.push_back(packet.length);
    serialized.push_back(packet.id);

    return serialized;
}

Serialized serialize_packet(const LoginStartPacket &packet)
{
    Serialized serialized;

    serialized.push_back(packet.length);
    serialized.push_back(packet.id);
    serialized.push_back(packet.username);

    return serialized;
}

Serialized serialize_packet(const KeepAliveClientPacket &packet)
{
    Serialized serialized;

    serialized.push_back(packet.length);
    serialized.push_back(packet.id);
    serialized.push_back(packet.rid);

    return serialized;
}

} // namespace riptide::net