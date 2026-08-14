#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "cell/cell.hpp"
#include "cell/nucleus/cell_nucleus.hpp"
#include "cell/nucleus/nucleolus/nucleolus.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION 4: NUCLEOLAR rRNA SYNTHESIS, TRANSIENT ASSOCIATION & RIBOSOME ASSEMBLY");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates the specialized role of the Nucleolus in transcribing 45S pre-rRNA via RNA Pol I,\n";
    std::cout << "  processing into 18S and 28S rRNAs, and assembling 40S and 60S subunits. Models how ribosomal assembly\n";
    std::cout << "  induces transient association of nucleolar components, accelerating further ribosome biogenesis.\n\n";

    CellNucleus nucleus;
    float cellular_atp = 4000.0f; // 4.0 mM ATP available

    std::cout << "1. Initial Nucleolar State:\n";
    std::cout << "  - Nucleolar Sub-Compartment: " << nucleus.getNucleolus().getName() << "\n";
    std::cout << "  - Nucleolar Protein Association Strength: " << nucleus.getNucleolus().getAssociationStrength() << " (baseline phase condensation)\n";
    std::cout << "  - Initial Cytosolic Ribosome Clusters: " << nucleus.getRibosomes().size() << "\n";
    std::cout << "  - Mature 18S rRNA Pool: " << nucleus.getNucleolus().get18SrRNAPool() << " uM\n";
    std::cout << "  - Mature 28S rRNA Pool: " << nucleus.getNucleolus().get28SrRNAPool() << " uM\n";

    std::cout << "\n2. First Round of Nucleolar Ribosome Assembly:\n";
    std::cout << "  - Transcribing 45S pre-rRNA and assembling 4 pre-ribosomal particles...\n";
    int assembled_round1 = nucleus.produceNewRibosomesInNucleolus(cellular_atp, 4);

    std::cout << "  -> Exported " << assembled_round1 << " new mature 80S ribosomes to the cytoplasm\n";
    std::cout << "  -> Transient Association Feedback: Nucleolar assembly increased component association strength to "
              << nucleus.getNucleolus().getAssociationStrength() << "\n";
    std::cout << "  -> Total Ribosome Network: " << nucleus.getRibosomes().size() << " clusters\n";
    std::cout << "  -> Remaining Cellular ATP: " << cellular_atp << " uM\n";

    std::cout << "\n3. Second Accelerated Round (Enhanced Nucleolar Condensation):\n";
    std::cout << "  - Elevated nucleolar association facilitates faster subunit assembly and processing...\n";
    int assembled_round2 = nucleus.produceNewRibosomesInNucleolus(cellular_atp, 6);

    std::cout << "  -> Exported " << assembled_round2 << " additional mature 80S ribosomes\n";
    std::cout << "  -> Updated Nucleolar Association Strength: " << nucleus.getNucleolus().getAssociationStrength() << "\n";
    std::cout << "  -> Total Active Cytosolic Ribosomes: " << nucleus.getRibosomes().size() << " clusters\n";

    std::cout << "\n4. Functional Protein Synthesis Test with Expanded Ribosome Machinery:\n";
    std::cout << "  - Transcribing and translating Actin (`ACTB`) across all " << nucleus.getRibosomes().size() << " ribosomal clusters...\n";
    auto actin_products = nucleus.expressProtein("ACTB", cellular_atp, 2.0f);

    std::cout << "  -> Synthesized " << actin_products.size() << " functional Actin microfilaments in a single burst!\n";
    std::cout << "  -> Total cumulative proteins synthesized: " << nucleus.getSynthesizedProteins().size() << "\n";
    std::cout << "  -> Post-synthesis Cellular ATP: " << cellular_atp << " uM\n";

    printHeader("DEMONSTRATION 4 COMPLETED SUCCESSFULLY");
    return 0;
}
