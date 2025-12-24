#include "PcapReader.hpp"
#include "Arbiter.hpp"
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: cme-arbitration <directory>\n";
        return 1;
    }
    try {
        PcapReader reader(14310, 15310);
        reader.readDirectory(argv[1]);

        // print number of packets read for side A
        // for (const auto& pkt : reader.sideA()) {
        //     std::cout << "Seq=" << pkt.seqNum()
        //             << " ArrivalNs=" << pkt.arrivalNs()
        //             << "\n";
        // }

        Arbiter arbiter;
        // Compute statistics comparing packets from side A and side B
        Stats stats = arbiter.compute(reader.sideA(), reader.sideB());

        // Print the computed statistics
        stats.print(std::cout);
    } catch (const std::exception& ex) {
        // Handle any errors that occur during processing
        std::cerr << "Error: " << ex.what() << "\n";
        return 2;
    }
    return 0;
}