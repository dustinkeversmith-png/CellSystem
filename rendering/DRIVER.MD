# construct a cell and render its cooresponding surfaces and hairs using its uv postiioning and coordinates, demonstrating good relative surfaces and projection

# cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE="C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
# cmake --build build --config Release
# .\build\Release\cell_render_app.exe


# g++ -std=c++17 -Icore core/ganglion/neurons/demonstrations/demo_sensory_neuron.cpp -o core/ganglion/neurons/demonstrations/demo_sensory_neuron.exe ; g++ -std=c++17 -Icore core/ganglion/neurons/demonstrations/demo_motor_neuron.cpp -o core/ganglion/neurons/demonstrations/demo_motor_neuron.exe ; g++ -std=c++17 -Icore core/ganglion/neurons/demonstrations/demo_pyramidal_neuron.cpp -o core/ganglion/neurons/demonstrations/demo_pyramidal_neuron.exe ; g++ -std=c++17 -Icore core/ganglion/neurons/demonstrations/demo_astrocyte.cpp -o core/ganglion/neurons/demonstrations/demo_astrocyte.exe ; g++ -std=c++17 -Icore core/ganglion/neurons/demonstrations/demo_betz_cell.cpp -o core/ganglion/neurons/demonstrations/demo_betz_cell.exe ; g++ -std=c++17 -Icore core/ganglion/neurons/demonstrations/demo_microglia.cpp -o core/ganglion/neurons/demonstrations/demo_microglia.exe ; g++ -std=c++17 -Icore -Iear ear/labyrinth_driver.cpp -o ear/labyrinth_driver.exe ; g++ -std=c++17 -Icore core/cell/driver.cpp -o core/cell/driver.exe ; g++ -std=c++17 -Icore core/cell/customizer.cpp -o core/cell/customizer.exe ; g++ -std=c++17 -Icore rendering/render_driver.cpp -lopengl32 -o rendering/render_driver.exe



