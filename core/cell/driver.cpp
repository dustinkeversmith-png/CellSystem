

#include "cell.hpp"


struct TectorialMembrane {



};

struct BasilarMembrane {

    // Cells // Create A hair Cell and the other cell floor
    // Cell inner_hair_cells(3k)
    // Inner line to send sound signals to the brain


    // Cell outer_hair_cells(12k)
    // Three outer lines to amplify sound signals

    // Position relative to the Organ of Corti with u'vs


    BasilarMembrane() {

        // Initialize the inner hair cell layers
        // The length of both the hair cell bodies and their microscopic "hairs" (stereocilia) changes systematically from the base of the cochlea to its apex
        // 


    }


    void initializeInnerHairCells() {
        
        // For each inner hair cell
        // Construct or use the builder pattern to create the cells the correct way


        const int num_hair_cells = 3000;

        for (int i = 0; i < num_hair_cells; ++i) {


            Cell new_cell;
            // uv relative to the organ of corti
            new_cell.setPosition(i % num_hair_cells , 1);

            CellStructuralComponent new_cell_apical_surface = CellApicalSurface();

            new_cell_apical_surface.setSurface(-1.0, 1.0, 0.8, 0.9);
            SteriociliaPatch new_steriocilia_patch = SteriociliaPatch();

            
            // For about a certain number of the steriocilia 
            for ( int j = 0; j < 100; ++j) {

                
                Steriocilia new_steriocilia;

                new_steriocilia.setHeight( i % num_hair_cells);
                new_steriocilia.setStiffness( i % num_hair_cells);
                new_steriocilia.setPosition( i % num_hair_cells, 1);

                TipLink new_tip_link;

                new_steriocilia.attach(new_tip_link);

                new_steriocilia_patch.attach( new_steriocilia );

            }

            new_cell_apical_surface.attach( new_steriocilia_patch );
            new_cell.attach( new_cell_apical_surface );




            


        }

    }


};


struct OrganOfCorti {



};

int main()
{

    // Use cells to simulate a sensory patch



};