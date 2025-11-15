#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <iomanip>

int main() {
    const std::string filename = "%TEMP%\mem.dmp";
    const std::string kek_targetname = "KEK.bin";
    const std::string pk_targetname = "PK.bin";
    const std::string db_targetname = "DB.bin";

    std::vector<unsigned char> KEKhead = {
        0x00, 0x00, 0x00, 0x00, 0x4B, 0x00, 0x45, 0x00, 0x4B, 0x00
    };

    std::vector<unsigned char> KEKend = {
        0x17, 0xA7, 0xDD
    };

    std::vector<unsigned char> PKhead = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x00, 0x4B, 0x00
    };

    std::vector<unsigned char> PKend = {
        0xC5, 0xB7, 0xBB
    };

    std::vector<unsigned char> DBhead = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x64, 0x00, 0x62, 0x00
    };

    std::vector<unsigned char> DBend = {
        0x6B, 0x2A, 0x4E
    };

    // Open input file
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "[-] Memdump not found: " << filename << "\n";
        return 1;
    }

    std::cout << "[+] Memdump found! Loading file into memory...\n";

    // Read entire file into buffer
    std::vector<unsigned char> buffer(std::istreambuf_iterator<char>(file), {});
    file.close();

    std::cout << "[+] File loaded (" << buffer.size() << " bytes). Searching for KEK, PK, and DB...\n";

    // ===== Search for KEK =====
    std::cout << "\n[*] Searching for KEK...\n";

    // Search for header
    auto addr1 = std::search(
        buffer.begin(),
        buffer.end(),
        KEKhead.begin(),
        KEKhead.end()
    );

    if (addr1 == buffer.end()) {
        std::cerr << "[-] KEK header not found\n";
        return 1;
    }

    size_t header_offset = std::distance(buffer.begin(), addr1);
    std::cout << "[+] KEK header found at offset: 0x"
        << std::hex << std::uppercase << header_offset << std::dec << "\n";

    // Search for footer (starting from header position)
    auto addr2 = std::search(
        addr1,
        buffer.end(),
        KEKend.begin(),
        KEKend.end()
    );

    if (addr2 == buffer.end()) {
        std::cerr << "[-] KEK footer not found\n";
        return 1;
    }

    size_t footer_offset = std::distance(buffer.begin(), addr2);
    std::cout << "[+] KEK footer found at offset: 0x"
        << std::hex << std::uppercase << footer_offset << std::dec << "\n";

    // Calculate size (exclude header, include footer bytes)
    auto data_start = addr1 + KEKhead.size();
    size_t kek_size = (addr2 - data_start) + KEKend.size();
    std::cout << "[+] KEK data size (without header): " << kek_size << " bytes\n";

    // Write extracted data to file (without header)
    std::ofstream kek_outfile(kek_targetname, std::ios::binary);
    if (!kek_outfile) {
        std::cerr << "[-] Failed to create output file: " << kek_targetname << "\n";
        return 1;
    }

    kek_outfile.write(reinterpret_cast<const char*>(&(*data_start)), kek_size);
    kek_outfile.close();

    if (kek_outfile.good()) {
        std::cout << "[+] KEK successfully extracted to: " << kek_targetname << "\n";
    }
    else {
        std::cerr << "[-] Error writing to KEK output file\n";
        return 1;
    }

    // ===== Search for PK =====
    std::cout << "\n[*] Searching for PK...\n";

    auto pk_addr1 = std::search(
        buffer.begin(),
        buffer.end(),
        PKhead.begin(),
        PKhead.end()
    );

    if (pk_addr1 == buffer.end()) {
        std::cerr << "[-] PK header not found\n";
        return 1;
    }

    size_t pk_header_offset = std::distance(buffer.begin(), pk_addr1);
    std::cout << "[+] PK header found at offset: 0x"
        << std::hex << std::uppercase << pk_header_offset << std::dec << "\n";

    // Search for PK footer (starting from header position)
    auto pk_addr2 = std::search(
        pk_addr1,
        buffer.end(),
        PKend.begin(),
        PKend.end()
    );

    if (pk_addr2 == buffer.end()) {
        std::cerr << "[-] PK footer not found\n";
        return 1;
    }

    size_t pk_footer_offset = std::distance(buffer.begin(), pk_addr2);
    std::cout << "[+] PK footer found at offset: 0x"
        << std::hex << std::uppercase << pk_footer_offset << std::dec << "\n";

    // Calculate size (exclude header, include footer bytes)
    auto pk_data_start = pk_addr1 + PKhead.size();
    size_t pk_size = (pk_addr2 - pk_data_start) + PKend.size();
    std::cout << "[+] PK data size (without header): " << pk_size << " bytes\n";

    // Write extracted PK data to file (without header)
    std::ofstream pk_outfile(pk_targetname, std::ios::binary);
    if (!pk_outfile) {
        std::cerr << "[-] Failed to create output file: " << pk_targetname << "\n";
        return 1;
    }

    pk_outfile.write(reinterpret_cast<const char*>(&(*pk_data_start)), pk_size);
    pk_outfile.close();

    if (pk_outfile.good()) {
        std::cout << "[+] PK successfully extracted to: " << pk_targetname << "\n";
    }
    else {
        std::cerr << "[-] Error writing to PK output file\n";
        return 1;
    }

    // ===== Search for DB =====
    std::cout << "\n[*] Searching for DB...\n";

    auto db_addr1 = std::search(
        buffer.begin(),
        buffer.end(),
        DBhead.begin(),
        DBhead.end()
    );

    if (db_addr1 == buffer.end()) {
        std::cerr << "[-] DB header not found\n";
        return 1;
    }

    size_t db_header_offset = std::distance(buffer.begin(), db_addr1);
    std::cout << "[+] DB header found at offset: 0x"
        << std::hex << std::uppercase << db_header_offset << std::dec << "\n";

    // Search for DB footer (starting from header position)
    auto db_addr2 = std::search(
        db_addr1,
        buffer.end(),
        DBend.begin(),
        DBend.end()
    );

    if (db_addr2 == buffer.end()) {
        std::cerr << "[-] DB footer not found\n";
        return 1;
    }

    size_t db_footer_offset = std::distance(buffer.begin(), db_addr2);
    std::cout << "[+] DB footer found at offset: 0x"
        << std::hex << std::uppercase << db_footer_offset << std::dec << "\n";

    // Calculate size (exclude header, include footer bytes)
    auto db_data_start = db_addr1 + DBhead.size();
    size_t db_size = (db_addr2 - db_data_start) + DBend.size();
    std::cout << "[+] DB data size (without header): " << db_size << " bytes\n";

    // Write extracted DB data to file (without header)
    std::ofstream db_outfile(db_targetname, std::ios::binary);
    if (!db_outfile) {
        std::cerr << "[-] Failed to create output file: " << db_targetname << "\n";
        return 1;
    }

    db_outfile.write(reinterpret_cast<const char*>(&(*db_data_start)), db_size);
    db_outfile.close();

    if (db_outfile.good()) {
        std::cout << "[+] DB successfully extracted to: " << db_targetname << "\n";
    }
    else {
        std::cerr << "[-] Error writing to DB output file\n";
        return 1;
    }

    return 0;
}