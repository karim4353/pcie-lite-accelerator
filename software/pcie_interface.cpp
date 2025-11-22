#include "pcie_interface.h"
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>

// Protocol must match verilator_fallback/cpp_tb.cpp
enum OPC : uint8_t { WREG=1, RREG=2, WMEM=3, RMEM=4 };

class SimBackend : public PcieInterface {
    int sock{-1};
public:
    ~SimBackend(){ if (sock!=-1) close(sock); }
    bool connect(const std::string &host, int port) override {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) return false;
        sockaddr_in addr{}; addr.sin_family = AF_INET; addr.sin_port = htons(port);
        if (inet_pton(AF_INET, host.c_str(), &addr.sin_addr) <= 0) return false;
        if (::connect(sock, (sockaddr*)&addr, sizeof(addr))<0) return false;
        return true;
    }
    bool write_reg(uint32_t addr, uint32_t value) override {
        uint8_t buf[1+4+4];
        buf[0] = WREG;
        uint32_t a = htonl(addr);
        uint32_t v = htonl(value);
        memcpy(buf+1, &a,4); memcpy(buf+1+4,&v,4);
        if (send(sock, buf, sizeof(buf), 0) != sizeof(buf)) return false;
        uint8_t ack; if (recv(sock, &ack, 1, MSG_WAITALL)<=0) return false;
        return ack==1;
    }
    bool read_reg(uint32_t addr, uint32_t &value) override {
        uint8_t buf[1+4];
        buf[0] = RREG; uint32_t a = htonl(addr); memcpy(buf+1,&a,4);
        if (send(sock, buf, sizeof(buf), 0) != sizeof(buf)) return false;
        uint8_t rbuf[4]; if (recv(sock, rbuf, 4, MSG_WAITALL)!=4) return false;
        memcpy(&value, rbuf, 4); value = ntohl(value); return true;
    }
    bool write_mem(uint32_t addr, const std::vector<uint8_t>& data) override {
        uint32_t len = data.size();
        std::vector<uint8_t> hdr(1+4+4);
        hdr[0] = WMEM;
        uint32_t a = htonl(addr), l = htonl(len);
        memcpy(hdr.data()+1, &a, 4); memcpy(hdr.data()+1+4, &l, 4);
        if (send(sock, hdr.data(), hdr.size(), 0) != (ssize_t)hdr.size()) return false;
        if (len>0) if (send(sock, data.data(), len, 0) != (ssize_t)len) return false;
        uint8_t ack; if (recv(sock, &ack, 1, MSG_WAITALL)<=0) return false;
        return ack==1;
    }
    bool read_mem(uint32_t addr, std::vector<uint8_t>& data, uint32_t len) override {
        std::vector<uint8_t> hdr(1+4+4); hdr[0]=RMEM;
        uint32_t a=htonl(addr), l=htonl(len);
        memcpy(hdr.data()+1,&a,4); memcpy(hdr.data()+1+4,&l,4);
        if (send(sock, hdr.data(), hdr.size(), 0) != (ssize_t)hdr.size()) return false;
        data.resize(len);
        ssize_t rr = recv(sock, data.data(), len, MSG_WAITALL);
        return rr==len;
    }
};

PcieInterface* make_sim_backend(){ return new SimBackend(); }

// hw backend is a placeholder - TODO: implement BAR mmap + kernel driver (vfio/uio)
class HwBackend : public PcieInterface {
public:
    bool connect(const std::string &host, int port) override { (void)host; (void)port; return false; }
    bool write_mem(uint32_t addr, const std::vector<uint8_t>& data) override { (void)addr;(void)data; return false; }
    bool read_mem(uint32_t addr, std::vector<uint8_t>& data, uint32_t len) override { (void)addr;(void)data;(void)len; return false; }
    bool write_reg(uint32_t addr, uint32_t value) override { (void)addr;(void)value; return false; }
    bool read_reg(uint32_t addr, uint32_t &value) override { (void)addr;(void)value; return false; }
};

PcieInterface* make_hw_backend(){ return new HwBackend(); }
