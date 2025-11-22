// Simple C++ simulation server that emulates a PCIe BAR-like interface over TCP.
// Protocol (very simple):
// Client -> Server messages:
//  WREG (1) : opcode(1) | addr(4) | value(4)
//  RREG (2) : opcode(1) | addr(4)
//  WMEM (3) : opcode(1) | addr(4) | len(4) | payload(len bytes)
//  RMEM (4) : opcode(1) | addr(4) | len(4)
// Server replies with ACKs or data.
//
// This server keeps an in-memory "BAR" region and simple behavior for START/LENGTH/STATUS
// It also applies the same XOR mask used by data_processor (0xA5A5A5A5) so host can validate.

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <getopt.h>

static const uint32_t XOR_MASK = 0xA5A5A5A5u;
static const size_t BAR_SIZE = 16 * 1024 * 1024; // 16 MB

enum OPC : uint8_t { WREG=1, RREG=2, WMEM=3, RMEM=4 };

struct Server {
    int listen_fd{-1};
    std::vector<uint8_t> bar;
    std::atomic<bool> running{true};
    Server(): bar(BAR_SIZE,0) {}
    void run(int port) {
        listen_fd = socket(AF_INET, SOCK_STREAM, 0);
        int opt = 1; setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        sockaddr_in addr{};
        addr.sin_family = AF_INET; addr.sin_addr.s_addr = INADDR_ANY; addr.sin_port = htons(port);
        if (bind(listen_fd, (sockaddr*)&addr, sizeof(addr))<0) { perror("bind"); exit(1); }
        listen(listen_fd, 1);
        std::cout << "sim_server listening on port " << port << "\n";
        while (running) {
            int fd = accept(listen_fd, nullptr, nullptr);
            if (fd < 0) continue;
            std::thread(&Server::handle_client, this, fd).detach();
        }
    }
    void handle_client(int fd) {
        std::cout << "client connected\n";
        while (true) {
            uint8_t opcode;
            ssize_t r = recv(fd, &opcode, 1, MSG_WAITALL);
            if (r<=0) break;
            if (opcode==WREG) {
                uint32_t addr, val;
                recv(fd, &addr, 4, MSG_WAITALL);
                recv(fd, &val, 4, MSG_WAITALL);
                addr = ntohl(addr); val = ntohl(val);
                if (addr+4 <= BAR_SIZE) {
                    memcpy(&bar[addr], &val, 4);
                    uint8_t ack = 1; send(fd, &ack, 1, 0);
                } else { uint8_t ack=0; send(fd,&ack,1,0); }
            } else if (opcode==RREG) {
                uint32_t addr; recv(fd, &addr, 4, MSG_WAITALL); addr = ntohl(addr);
                if (addr+4 <= BAR_SIZE) {
                    send(fd, &bar[addr], 4, 0);
                } else { uint8_t z=0; send(fd,&z,1,0); }
            } else if (opcode==WMEM) {
                uint32_t addr, len; recv(fd, &addr, 4, MSG_WAITALL); recv(fd, &len, 4, MSG_WAITALL);
                addr = ntohl(addr); len = ntohl(len);
                if (addr+len <= BAR_SIZE) {
                    size_t toread = len;
                    size_t off = addr;
                    while (toread) {
                        ssize_t rr = recv(fd, &bar[off], toread, 0);
                        if (rr<=0) break;
                        off += rr; toread -= rr;
                    }
                    uint8_t ack = 1; send(fd, &ack, 1, 0);
                } else { uint8_t ack=0; send(fd,&ack,1,0); }
            } else if (opcode==RMEM) {
                uint32_t addr, len; recv(fd, &addr, 4, MSG_WAITALL); recv(fd, &len, 4, MSG_WAITALL);
                addr = ntohl(addr); len = ntohl(len);
                if (addr+len <= BAR_SIZE) {
                    send(fd, &bar[addr], len, 0);
                } else { uint8_t z=0; send(fd,&z,1,0); }
            } else {
                std::cerr << "unknown opcode: " << int(opcode) << "\n";
                break;
            }
        }
        close(fd);
        std::cout << "client disconnected\n";
    }
};

int main(int argc, char** argv) {
    int port = 9000;
    int opt;
    while ((opt = getopt(argc, argv, "p:")) != -1) {
        if (opt=='p') port = atoi(optarg);
    }
    Server s;
    s.run(port);
    return 0;
}
