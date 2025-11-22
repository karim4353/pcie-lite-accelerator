#include "pcie_interface.h"
#include "util/timers.h"
#include <iostream>
#include <vector>
#include <cstring>
#include <random>
#include <chrono>
#include <thread>
#include <getopt.h>
#include <fstream>

static const uint32_t REG_START = 0x00;
static const uint32_t REG_LENGTH = 0x04;
static const uint32_t REG_STATUS = 0x08;
static const uint32_t REG_ERROR  = 0x0C;
static const uint32_t DATA_BASE = 0x1000; // offset for payloads in BAR (bytes)

int main(int argc, char** argv) {
    std::string sim_host = "127.0.0.1";
    int sim_port = 9000;
    std::string payload_file="";
    bool quick=false;
    int opt;
    while ((opt = getopt(argc, argv, "h:p:f:q"))!=-1) {
        if (opt=='h') sim_host = optarg;
        if (opt=='p') sim_port = atoi(optarg);
        if (opt=='f') payload_file = optarg;
        if (opt=='q') quick=true;
    }

    PcieInterface* iface = make_sim_backend();
    if (!iface->connect(sim_host, sim_port)) {
        std::cerr << "Failed to connect to sim backend\n";
        return 1;
    }

    std::vector<uint8_t> payload;
    if (!payload_file.empty()) {
        std::ifstream ifs(payload_file, std::ios::binary);
        payload.assign((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
    } else {
        // generate pseudo-random payload
        size_t words = quick ? 1024 : 65536;
        payload.resize(words * 4);
        std::mt19937 rng(12345);
        for (size_t i=0;i<payload.size();++i) payload[i] = (uint8_t)rng();
    }

    // write payload to BAR
    uint32_t addr = DATA_BASE;
    {
        ScopedTimer t("write_mem"); 
        if (!iface->write_mem(addr, payload)) { std::cerr<<"write_mem failed\n"; return 2; }
    }
    // write length (words) and start
    uint32_t length_words = payload.size()/4;
    iface->write_reg(REG_LENGTH, length_words);
    iface->write_reg(REG_START, 1);

    // poll status until done
    uint32_t status = 0;
    auto t0 = std::chrono::high_resolution_clock::now();
    while (true) {
        if (!iface->read_reg(REG_STATUS, status)) { std::cerr<<"read_reg failed\n"; return 3; }
        if (status & 0x80000000u) break; // done bit is MSB (example)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double secs = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0).count() / 1e6;

    // read back result
    std::vector<uint8_t> result;
    result.resize(payload.size());
    iface->read_mem(addr, result, result.size());

    // validate (XOR mask)
    uint32_t mask = 0xA5A5A5A5u;
    bool ok = true;
    for (size_t i=0;i<result.size(); i+=4) {
        uint32_t v = 0; memcpy(&v, &payload[i], 4);
        uint32_t r = 0; memcpy(&r, &result[i], 4);
        uint32_t expect = v ^ mask;
        if (r != expect) { ok = false; break; }
    }

    std::cout << "Payload words: " << length_words << " time(s): " << secs << " throughput MB/s: " << ((payload.size()/1e6)/secs) << "\n";
    std::cout << "Validation: " << (ok?"PASS":"FAIL") << "\n";

    // write a quick summary file for python analysis
    std::ofstream sumf("../out/summary.csv");
    sumf << "words,time_s,throughput_MBps,pass\n";
    sumf << length_words << "," << secs << "," << ((payload.size()/1e6)/secs) << "," << (ok?1:0) << "\n";
    sumf.close();

    delete iface;
    return ok?0:4;
}
