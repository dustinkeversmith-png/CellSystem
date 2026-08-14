#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "cell/nucleus/nuclear_envelope.hpp"
#include "cell/nucleus/cell_nucleus.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION 5: NUCLEAR ENVELOPE ASSEMBLY & DISASSEMBLY CYCLE");

    std::cout << "Description (Reference: https://en.wikipedia.org/wiki/Cell_nucleus#Nuclear_membrane_and_pores):\n";
    std::cout << "  Demonstrates the dynamic cell cycle-dependent disassembly of the nuclear envelope\n";
    std::cout << "  and nuclear lamina during open mitosis (prophase/prometaphase), and its subsequent\n";
    std::cout << "  post-mitotic reassembly and nuclear pore complex (NPC) reformation in telophase.\n\n";

    NuclearEnvelope envelope;

    // 1. Interphase State
    std::cout << "[Phase 1: G2 Interphase - Intact Nuclear Boundary]:\n";
    std::cout << "  - Envelope Status: " << (envelope.isIntact() ? "INTACT & FUNCTIONAL" : "DISASSEMBLED") << "\n";
    std::cout << "  - Nuclear Lamina Phosphorylation: " << envelope.getPhosphorylationLevel() * 100.0f << " % (hypophosphorylated, polymerized mesh)\n";
    std::cout << "  - Active Nuclear Pore Complexes (NPCs): " << envelope.getActiveNPCCount() << " intact pores\n";
    std::cout << "  - Membrane Vesiculation / Dispersion: " << envelope.getVesicleDispersion() * 100.0f << " %\n";
    std::cout << "  - Function: Strictly regulates nucleocytoplasmic transport and anchors chromatin.\n";

    // 2. Prophase / Prometaphase Entry - Nuclear Envelope Breakdown (NEBD)
    std::cout << "\n[Phase 2: Mitotic Entry (Prophase / Prometaphase) - Disassembly]:\n";
    std::cout << "  - CDK1/Cyclin B kinase phosphorylates specific Ser/Thr residues on Lamin A, B, and C...\n";
    std::cout << "  - Nuclear lamina depolymerizes into soluble dimers...\n";
    std::cout << "  - 3000 Nuclear Pore Complexes disassemble into constituent nucleoporin subcomplexes...\n";
    envelope.disassembleForMitosis();

    std::cout << "  -> Envelope Status: FULLY DISASSEMBLED (Metaphase)\n";
    std::cout << "  -> Lamina Phosphorylation Level: " << envelope.getPhosphorylationLevel() * 100.0f << " % (hyperphosphorylated)\n";
    std::cout << "  -> Active Intact NPCs: " << envelope.getActiveNPCCount() << " (dissociated)\n";
    std::cout << "  -> Nuclear Membrane Vesiculation: " << envelope.getVesicleDispersion() * 100.0f << " % (absorbed into mitotic ER)\n";
    std::cout << "  -> Allows mitotic spindle microtubules free access to kinetochores and chromosomes!\n";

    // 3. Telophase / Early G1 - Nuclear Envelope Reassembly
    std::cout << "\n[Phase 3: Mitotic Exit (Telophase / Cytokinesis) - Post-Mitotic Reassembly]:\n";
    std::cout << "  - Protein phosphatases (PP1 and PP2A) dephosphorylate nuclear lamins and nucleoporins...\n";
    std::cout << "  - ER-derived membrane vesicles bind chromatin surface and fuse into inner and outer nuclear membranes...\n";
    std::cout << "  - Nuclear Pore Complexes reassemble into double-membrane pores...\n";
    envelope.reassembleAfterMitosis();

    std::cout << "  -> Envelope Status: " << (envelope.isIntact() ? "REASSEMBLED & INTACT" : "DISASSEMBLED") << "\n";
    std::cout << "  -> Lamina Phosphorylation Level: " << envelope.getPhosphorylationLevel() * 100.0f << " % (dephosphorylated)\n";
    std::cout << "  -> Active Intact NPCs: " << envelope.getActiveNPCCount() << " functional pores restored\n";
    std::cout << "  -> Membrane Vesiculation: " << envelope.getVesicleDispersion() * 100.0f << " %\n";
    std::cout << "  -> Nuclear boundary is sealed, and selective import/export resumes!\n";

    printHeader("DEMONSTRATION 5 COMPLETED SUCCESSFULLY");
    return 0;
}
