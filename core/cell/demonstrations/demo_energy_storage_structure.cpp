#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION 2: CELL ENERGY INTAKE, STORAGE & STRUCTURAL REMODELING");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates feeding a cell metabolic substrates, converting energy via mitochondrial\n";
    std::cout << "  respiration, storing energy in ATP, phosphocreatine, and glycogen pools, and utilizing\n";
    std::cout << "  stored energy to remodel cytoskeletal actin density and somatic cell dimensions.\n\n";

    Cell cell("Metabolically Responsive Outer Hair Cell", UVPoint(0.5f, 0.5f));
    
    auto apical = std::make_shared<CellApicalSurface>("Apical Stereocilia Patch");
    apical->attach(SteriociliaPatch(20, 1.0f, 1.2f, 5.0f));
    cell.attach(apical);

    auto lateral = std::make_shared<CellLateralSurface>("Prestin Lateral Wall");
    lateral->withElectromotileMotors(10000.0f);
    cell.attach(lateral);

    std::cout << "1. Initial Bioenergetic & Structural Baselines:\n";
    std::cout << "  - ATP Pool: " << cell.getATPPool_uM() << " uM\n";
    std::cout << "  - Phosphocreatine Buffer: " << cell.getPhosphocreatine_uM() << " uM\n";
    std::cout << "  - Glycogen Storage: " << cell.getGlycogen_ug() << " ug\n";
    std::cout << "  - Somatic Cell Length: " << cell.getCellLength_um() << " um\n";
    std::cout << "  - Stereocilia Actin Density: " << cell.getActinDensity() << " (relative index)\n";

    std::cout << "\n2. Metabolic Feeding & Energy Charging:\n";
    float glucose_dose = 60.0f; // 60 uM glucose influx
    float oxygen_level = 200.0f;
    float generated_atp = cell.metabolizeNutrients(glucose_dose, oxygen_level);

    std::cout << "  - Ingested: " << glucose_dose << " uM Glucose with " << oxygen_level << " uM O2\n";
    std::cout << "  - Mitochondria Generated: " << generated_atp << " uM ATP via oxidative phosphorylation\n";
    std::cout << "  - Charged ATP Pool: " << cell.getATPPool_uM() << " uM\n";
    std::cout << "  - Buffered Phosphocreatine: " << cell.getPhosphocreatine_uM() << " uM\n";
    std::cout << "  - Glycogen Granules: " << cell.getGlycogen_ug() << " ug\n";

    std::cout << "\n3. Structural Remodeling (Actin Polymerization & Somatic Elongation):\n";
    std::cout << "  - Consuming energy for actin microfilament assembly (+0.8 density) and cell somatic growth (+15.0 um)...\n";
    cell.remodelStructure(0.8f, 15.0f);

    std::cout << "  - New Stereocilia Actin Density: " << cell.getActinDensity() << " (reinforced mechanical stiffness)\n";
    std::cout << "  - New Somatic Cell Length: " << cell.getCellLength_um() << " um (expanded receptor surface area)\n";
    std::cout << "  - Post-remodeling ATP Pool: " << cell.getATPPool_uM() << " uM\n";
    std::cout << "  - Remaining Phosphocreatine Buffer: " << cell.getPhosphocreatine_uM() << " uM\n";

    std::cout << "\n4. High Workload Stress Consumption:\n";
    std::cout << "  - Consuming energy under intense acoustic workload and somatic motor motility...\n";
    cell.remodelStructure(0.4f, 10.0f);
    std::cout << "  - Final Cell Length: " << cell.getCellLength_um() << " um\n";
    std::cout << "  - Final Actin Density: " << cell.getActinDensity() << "\n";
    std::cout << "  - Remaining ATP Pool: " << cell.getATPPool_uM() << " uM\n";

    printHeader("DEMONSTRATION 2 COMPLETED SUCCESSFULLY");
    return 0;
}
