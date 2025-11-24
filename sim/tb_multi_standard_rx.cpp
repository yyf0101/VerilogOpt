
#include "Vmulti_standard_rx.h"
#include "verilated.h"
#include "verilated_vcd_c.h"
#include <iostream>
#include <fstream>
#include <vector>

std::vector<std::pair<int16_t,int16_t>> load_symbols(const std::string &filename) {
    std::ifstream file(filename);
    std::vector<std::pair<int16_t,int16_t>> symbols;
    int re, im;
    while (file >> re >> im) {
        symbols.emplace_back((int16_t)re, (int16_t)im);
    }
    return symbols;
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    Verilated::traceEverOn(true); // 开启追踪
    Vmulti_standard_rx *top = new Vmulti_standard_rx;
    VerilatedVcdC* tfp = new VerilatedVcdC;
    top->trace(tfp, 99);
    tfp->open("wave.vcd");
    vluint64_t sim_time = 0;

    // 加载三种模式的符号
    auto lte_syms = load_symbols("LTE_symbols.txt");
    auto nr_syms  = load_symbols("NR_symbols.txt");
    auto wifi_syms= load_symbols("WiFi_symbols.txt");

    size_t idx = 0;
    auto current_syms = lte_syms;

    top->clk = 0;
    top->rst = 1;
    top->mode_sel = 0; // 初始LTE
    top->eval();
    top->rst = 0;

    while (!Verilated::gotFinish() && sim_time < 20000) {
        if (sim_time % 2 == 0) {
            top->clk = 0;
            // Drive inputs on falling edge
            if (sim_time == 2000) { 
                top->mode_sel = 1; 
                current_syms = nr_syms; 
                idx = 0; 
                std::cout << "Switching to NR at time " << sim_time << std::endl;
            }
            if (sim_time == 10000) { 
                top->mode_sel = 2; 
                current_syms = wifi_syms; 
                idx = 0; 
                std::cout << "Switching to WiFi at time " << sim_time << std::endl;
            }

            if (idx < current_syms.size()) {
                top->din_re = current_syms[idx].first;
                top->din_im = current_syms[idx].second;
                top->din_valid = 1;
                idx++;
            } else {
                top->din_valid = 0;
                top->din_re = 0;
                top->din_im = 0;
            }
        } else {
            top->clk = 1;
        }

        top->eval();
        tfp->dump(sim_time); // 每个时间步dump

        if (top->clk == 1 && top->bits_valid) {
             std::cout << "Time: " << sim_time
                       << " Mode: " << (int)top->mode_sel
                       << " Bits: " << (int)top->bits_out << std::endl;
        }
        
        // Check for sync found
        // Accessing internal signals in Verilator requires public or accessing via scope, 
        // but here we only have ports. 
        // Let's just rely on bits_valid which implies sync was found (in current logic? No).
        // In current logic, demapper depends on sym_valid.
        // In multi_standard_rx.v: .sym_valid(sync_found)
        // So if bits_valid is high, sync was found.
        
        sim_time++;
    }

    tfp->close();
    delete tfp;
    delete top;
    return 0;
}
