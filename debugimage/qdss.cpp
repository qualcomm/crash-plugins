/**
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * SPDX-License-Identifier: GPL-2.0-only
 */

#include <fstream>
#include <sys/stat.h>
#include "debugimage.h"
#include "qdss.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpointer-arith"

struct Tmc_reg_desc {
    const char* name;
    uint32_t offset;
    const char* desc;
};

/* TMC register block */
static const Tmc_reg_desc tmc_regs[] = {
    {"RSZ",         0x004, "RAM Size"},
    {"STS",         0x00C, "Status Register"},
    {"RRD",         0x010, "RAM Read Data Register"},
    {"RRP",         0x014, "RAM Read Pointer Register"},
    {"RWP",         0x018, "RAM Write Pointer Register"},
    {"TRG",         0x01C, "Trigger Counter Register"},
    {"CTL",         0x020, "Control Register"},
    {"RWD",         0x024, "RAM Write Data Register"},
    {"MODE",        0x028, "Mode Register"},
    {"LBUFLEVEL",   0x02C, "Latched Buffer Fill Level"},
    {"CBUFLEVEL",   0x030, "Current Buffer Fill Level"},
    {"BUFWM",       0x034, "Buffer Level Water Mark"},
    {"RRPHI",       0x038, "RAM Read Pointer High Register"},
    {"RWPHI",       0x03C, "RAM Write Pointer High Register"},
    {"AXICTL",      0x110, "AXI Control Register"},
    {"DBALO",       0x118, "Data Buffer Address Low Register"},
    {"DBAHI",       0x11C, "Data Buffer Address High Register"},
    {"FFSR",        0x300, "Formatter and Flush Status Register"},
    {"FFCR",        0x304, "Formatter and Flush Control Register"},
    {"PSCR",        0x308, "Periodic Synchronization Counter Register"},
    {"ITATBMDATA0", 0xED0, "Integration Test ATB Master Data Register 0"},
    {"ITATBMCTR2",  0xED4, "Integration Test ATB Master Interface Control 2 Register"},
    {"ITATBMCTR1",  0xED8, "Integration Test ATB Master Control Register 1"},
    {"ITATBMCTR0",  0xEDC, "Integration Test ATB Master Interface Control 0 Register"},
    {"ITMISCOP0",   0xEE0, "Integration Test Miscellaneous Output Register 0"},
    {"ITTRFLIN",    0xEE8, "Integration Test Trigger In and Flush In Register"},
    {"ITATBDATA0",  0xEEC, "Integration Test ATB Data Register 0"},
    {"ITATBCTR2",   0xEF0, "Integration Test ATB Control 2 Register"},
    {"ITATBCTR1",   0xEF4, "Integration Test ATB Control 1 Register"},
    {"ITATBCTR0",   0xEF8, "Integration Test ATB Control 0 Register"},
    {"ITCTRL",      0xF00, "Integration Mode Control Register"},
    {"CLAIMSET",    0xFA0, "Claim Tag Set Register"},
    {"CLAIMCLR",    0xFA4, "Claim Tag Clear Register"},
    {"LAR",         0xFB0, "Lock Access Register"},
    {"LSR",         0xFB4, "Lock Status Register"},
    {"AUTHSTATUS",  0xFB8, "Authentication Status Register"},
    {"DEVID",       0xFC8, "Device Configuration Register"},
    {"DEVTYPE",     0xFCC, "Device Type Identifier Register"},
    {"PERIPHID4",   0xFD0, "Peripheral ID4 Register"},
    {"PERIPHID5",   0xFD4, "Peripheral ID5 Register"},
    {"PERIPHID6",   0xFD8, "Peripheral ID6 Register"},
    {"PERIPHID7",   0xFDC, "Peripheral ID7 Register"},
    {"PERIPHID0",   0xFE0, "Peripheral ID0 Register"},
    {"PERIPHID1",   0xFE4, "Peripheral ID1 Register"},
    {"PERIPHID2",   0xFE8, "Peripheral ID2 Register"},
    {"PERIPHID3",   0xFEC, "Peripheral ID3 Register"},
    {"COMPID0",     0xFF0, "Component ID0 Register"},
    {"COMPID1",     0xFF4, "Component ID1 Register"},
    {"COMPID2",     0xFF8, "Component ID2 Register"},
    {"COMPID3",     0xFFC, "Component ID3 Register"},
};

Qdss::Qdss() {}

void Qdss::cmd_main(void) {}

void Qdss::init_offset(void) {}

void Qdss::init_command(void) {}

std::string Qdss::get_qdss_path(const std::string& file_name) {
    std::stringstream ss;
    ss << get_curpath().str() << "/qdss";
    std::string qdss_dir = ss.str();
    mkdir(qdss_dir.c_str(), 0777);
    ss << "/" << file_name;
    return ss.str();
}

bool Qdss::dump_regs(std::shared_ptr<Dump_entry> entry_ptr, const std::string& file_name) {
    if (entry_ptr->data_len < 0x1000) {
        LOGW("TMC registers block of %s is too short: %#lx",
                entry_ptr->data_name.c_str(), (ulong)entry_ptr->data_len);
        return false;
    }
    std::string path = get_qdss_path(file_name);
    std::ofstream out(path);
    if (!out.is_open()) {
        LOGE("Failed to open %s", path.c_str());
        return false;
    }
    LOGD("Decoding TMC registers of %s at %#lx, len %lu",
        entry_ptr->data_name.c_str(), (ulong)entry_ptr->data_addr, (ulong)entry_ptr->data_len);
    char line[256];
    for (const auto& reg : tmc_regs) {
        uint32_t val = read_uint(entry_ptr->data_addr + reg.offset, reg.name, false);
        snprintf(line, sizeof(line), "%s (%s): %x\n", reg.name, reg.desc, val);
        out << line;
    }
    out.close();
    PRINT("Saved TMC registers: %s\n", path.c_str());
    return true;
}

#pragma GCC diagnostic pop
