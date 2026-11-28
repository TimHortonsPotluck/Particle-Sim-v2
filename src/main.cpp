#include <vector>
#include <array>
#include <chrono>
#include <thread>
#include <SFML/Graphics.hpp>


#include "Solver.h"
#include "Particle.h"
#include "Renderer.h"
#include "Print.h"
#include "Random.h"
#include "Button.h"
#include "TextBox.h"

using namespace Printing;

void fillWithParticlesSquare(Solver& solver, int num, double radius) {
	// assumes square, using the smaller of the two dimentions, then removes wall_spacing from each side to account for walls
	const double wall_spacing = radius * 1.5;
	const double len = std::min(solver.getWindowSize().x, solver.getWindowSize().y) - 2 * wall_spacing;
	const double particles_per_side = std::sqrt(num);
	const double space_per_particle = len / particles_per_side;

	for (int i = 0; i < num; i++) {
		solver.addParticle(
			sf::Vector2<double>{
			wall_spacing + space_per_particle * std::fmod(i, particles_per_side), 
				wall_spacing + space_per_particle * std::floor(i / particles_per_side)},
			0, radius);
	}
}

void fillWithParticlesFull(Solver& solver, int num, double radius) {
	// this seems to work fine
	const double wall_spacing = radius * 1.5;
	const double len_x = solver.getWindowSize().x - 2 * wall_spacing;
	const double len_y = solver.getWindowSize().y - 2 * wall_spacing;
	const double area_per_particle = len_x * len_y / num;
	const double space_per_particle = std::sqrt(area_per_particle);
	const double particles_per_row = len_x / space_per_particle;
	//println(space_per_particle);
	for (int i = 0; i < num; i++) {
		solver.addParticle(
			sf::Vector2<double>{
			wall_spacing + space_per_particle * std::fmod(i, particles_per_row),
				wall_spacing + space_per_particle * std::floor(i / particles_per_row)},
			0, radius);
	}
}

void makeParticleTriagularPacking(Solver& solver, double x, double y, int num, double spacing, double radius, double angle) {
	const int particles_per_row = static_cast<int>(std::sqrt(std::sqrt(3) * .5 * num));
	int row = 0;
	for (int i = 0; i < num; i++) {
		row = static_cast<int>(std::floor(i / particles_per_row));
		const sf::Vector2<double> raw_pos{ (row % 2) * .5 * spacing + spacing * (i % particles_per_row),
				spacing * .5 * std::sqrt(3) * std::floor(i / particles_per_row) };
		solver.addParticle(
			raw_pos.rotatedBy(sf::degrees(angle)) + sf::Vector2<double>{x, y},
			0, radius);
	}
}

void addHexProjectile(Solver& solver, double x, double y, double spacing, double radius, double speed) {
	solver.addParticle({x, y}, 0, radius);
	solver.addParticle({ x + radius, y }, 0, radius);
	solver.addParticle({ x - radius, y }, 0, radius);
	solver.addParticle({ x + radius * .5, y + radius * std::sqrt(3) * .5 }, 0, radius);
	solver.addParticle({ x + radius * .5, y - radius * std::sqrt(3) * .5 }, 0, radius);
	solver.addParticle({ x - radius * .5, y + radius * std::sqrt(3) * .5 }, 0, radius);
	solver.addParticle({ x - radius * .5, y - radius * std::sqrt(3) * .5 }, 0, radius);
	for (int i = 0; i < 7; i++) {
		solver.setParticleVel(solver.getNumParticles() - 1 - i, { speed, 0 });
	}
}

int main() {
	
	enum class ProgramState {
		Menu,
		Simulation
	};

	ProgramState state{
		ProgramState::Simulation
	};
	
	constexpr int width{ 1200 };
	constexpr int height{ 1200 };

	sf::ContextSettings settings;
	settings.antiAliasingLevel = 1;

	sf::RenderWindow window( sf::VideoMode( { width, height } ), "Better Particles", sf::Style::Default, sf::State::Windowed, settings);

	const size_t max_num_threads = std::thread::hardware_concurrency(); // 32 for me

	double sim_dt = .01;
	double particle_radius = 5; // just for drawing purposes, probably want same as lj_r0
	double lj_r0 = 5;
	double lj_depth = 2;
	double lj_cutoff = 17; // check solver.h for more on these

	Solver solver{ window.getSize(), lj_cutoff, 1}; // the grid size should be at least the LJ cutoff
	solver.setSimDT(sim_dt);
	solver.setLJR0(lj_r0);
	solver.setLJDepth(lj_depth);
	solver.setLJCutoff(lj_cutoff);
	solver.setLJWallFriction(0);
	solver.setLinearDamping(0);

	Renderer renderer{ window };

	if (state == ProgramState::Simulation) {
		// fillWithParticlesFull(solver, 100, particle_radius);
		makeParticleTriagularPacking(solver, 100, 50, 50000, lj_r0, particle_radius, 0);
		solver.randomizeParticleVels(1);
	}

	sf::Font font;
	if (!font.openFromFile("resources/Swansea-q3pd.ttf")) {
		println("unable to open file");
	}

	Button startButton_full(
		{ 250.f, 550.f },
		{ 200.f, 50.f },
		font,
		"Start With Even Spacing");

	Button startButton_triangular(
		{ 250.f, 610.f },
		{ 200.f, 50.f },
		font,
		"Start With Max Packing");

	TextBox particleCountBox(
		{ 250.f, 100.f },
		{ 200.f, 40.f },
		font);
	TextBox particleCountBox_label(
		{ 40.f, 100.f },
		{ 200.f, 40.f },
		font);
	particleCountBox_label.setText("Num Particles:");

	TextBox particleVelBox(
		{ 250.f, 150.f },
		{ 200.f, 40.f },
		font);
	TextBox particleVelBox_label(
		{ 40.f, 150.f },
		{ 200.f, 40.f },
		font);
	particleVelBox_label.setText("Max Rand Vel:");

	TextBox airFricBox(
		{ 700.f, 100.f },
		{ 200.f, 40.f },
		font);
	TextBox airFricBox_label(
		{ 490.f, 100.f },
		{ 200.f, 40.f },
		font);
	airFricBox_label.setText("Air Friction:");

	TextBox wallFricBox(
		{ 700.f, 150.f },
		{ 200.f, 40.f },
		font);
	TextBox wallFricBox_label(
		{ 490.f, 150.f },
		{ 200.f, 40.f },
		font);
	wallFricBox_label.setText("Wall Friction:");

	TextBox threadsBox(
		{ 700.f, 200.f },
		{ 200.f, 40.f },
		font);
	TextBox threadsBox_label(
		{ 490.f, 200.f },
		{ 200.f, 40.f },
		font);
	threadsBox_label.setText("Num Threads:");

	TextBox packingXBox(
		{ 250.f, 200.f },
		{ 200.f, 40.f },
		font);
	TextBox packingXBox_label(
		{ 40.f, 200.f },
		{ 200.f, 40.f },
		font);
	packingXBox_label.setText("Tri X Pos:");

	TextBox packingYBox(
		{ 250.f, 250.f },
		{ 200.f, 40.f },
		font);
	TextBox packingYBox_label(
		{ 40.f, 250.f },
		{ 200.f, 40.f },
		font);
	packingYBox_label.setText("Tri Y Pos:");

	TextBox packingAngleBox(
		{ 250.f, 300.f },
		{ 200.f, 40.f },
		font);
	TextBox packingAngleBox_label(
		{ 40.f, 300.f },
		{ 200.f, 40.f },
		font);
	packingAngleBox_label.setText("Tri Angle:");

	particleCountBox.setText("10000");
	particleVelBox.setText("1");
	airFricBox.setText("0");
	wallFricBox.setText("0");
	packingXBox.setText("10");
	packingYBox.setText("10");
	packingAngleBox.setText("0");
	threadsBox.setText("1");

	//solver.addParticle(sf::Vector2<double>{100, 100}, 0, particle_radius);
	//solver.addParticle(sf::Vector2<double>{120, 100}, 0, particle_radius);
	//solver.addParticle(sf::Vector2<double>{150, 100}, 0, particle_radius);
	//solver.addParticle(sf::Vector2<double>{200, 100}, 0, particle_radius);
	//solver.setPartVel(0, {10, 0});
	//for (int i = 0; i < 20; i++) { // square
	//	for (int j = 0; j < 20; j++) {
	//		solver.addParticle(sf::Vector2<double>{width * .5 - 75.*2 + 15. * i, height * .5 - 75.*2 + 15. * j}, 0, 10);
	//	}
	//}
	//fillWithParticlesSquare(solver, 10000, particle_radius);
	//fillWithParticlesFull(solver, 100, particle_radius);
	//makeParticleTriagularPacking(solver, 100, 50, 40000, lj_r0, particle_radius, 0);
	//solver.randomizeParticleVels(1);
	
	//addHexProjectile(solver, 50, 500+1, lj_r0, particle_radius, 50);
	//addHexProjectile(solver, 50, 500+.866*15, lj_r0, particle_radius, 50);

	//addHexProjectile(solver, 50, 1000, lj_r0, particle_radius, 50);

	auto start_frame_time = std::chrono::high_resolution_clock::now();
	auto end_frame_time = std::chrono::high_resolution_clock::now();
	int frame{ 0 };
	int frame_avg{ 1000 };
	double milli_accu{ 0 };

	int render_every = 20; // num frames

	while ( window.isOpen() ) {
		start_frame_time = std::chrono::high_resolution_clock::now();
		while ( const std::optional event = window.pollEvent() ) {
			if ( event->is<sf::Event::Closed>() )
				window.close();
			if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {
				if (state == ProgramState::Simulation) {
					if (mouseButtonPressed->button == sf::Mouse::Button::Right) {
						sf::Vector2<double> localPosition = static_cast<sf::Vector2<double>>(sf::Mouse::getPosition(window));
						solver.addParticle(localPosition, 0, particle_radius);
						solver.setParticleVel(solver.getNumParticles() - 1, { 40, 0 });
					}
					if (mouseButtonPressed->button == sf::Mouse::Button::Left) {
						sf::Vector2<double> localPosition = static_cast<sf::Vector2<double>>(sf::Mouse::getPosition(window));
						solver.addParticle(localPosition, 0, particle_radius);
					}
					if (mouseButtonPressed->button == sf::Mouse::Button::Middle) { // make hexagon of moving particles
						sf::Vector2<double> localPosition = static_cast<sf::Vector2<double>>(sf::Mouse::getPosition(window));
						addHexProjectile(solver, localPosition.x, localPosition.y, lj_r0, particle_radius, 40);
					}
				}
			}
			particleCountBox.processEvent(
				*event,
				window);
			particleVelBox.processEvent(
				*event,
				window);
			airFricBox.processEvent(
				*event,
				window);
			wallFricBox.processEvent(
				*event,
				window);
			packingXBox.processEvent(
				*event,
				window);
			packingYBox.processEvent(
				*event,
				window);
			packingAngleBox.processEvent(
				*event,
				window);
			threadsBox.processEvent(
				*event,
				window);
			if (const auto* mousePressed =
				event->getIf<sf::Event::MouseButtonPressed>()) {
				sf::Vector2f mousePos{
					static_cast<float>(mousePressed->position.x),
					static_cast<float>(mousePressed->position.y)
				};

				if (state == ProgramState::Menu &&
					(startButton_full.isClicked(mousePos) || startButton_triangular.isClicked(mousePos))) {
					int num_particles =
						particleCountBox.getInt();

					solver.setLJWallFriction(wallFricBox.getDouble());
					solver.setLinearDamping(airFricBox.getDouble());

					if (startButton_full.isClicked(mousePos)) {
						fillWithParticlesFull(
							solver,
							num_particles,
							particle_radius);
					}
					if (startButton_triangular.isClicked(mousePos)) {
						makeParticleTriagularPacking(
							solver, packingXBox.getDouble(), packingYBox.getDouble(),
							num_particles, lj_r0,
							particle_radius, packingAngleBox.getDouble());
					}

					solver.setNumThreads(std::min(static_cast<size_t>(threadsBox.getInt()), max_num_threads));
					solver.randomizeParticleVels(particleVelBox.getDouble());
					state = ProgramState::Simulation;
				}
			}

		}

		if (state == ProgramState::Simulation) {
			solver.update();
		}

		if (frame % render_every == 0) {
			window.clear();
			if (state == ProgramState::Menu) {
				startButton_full.draw(window);
				startButton_triangular.draw(window);
				particleCountBox.draw(window);
				particleVelBox.draw(window);
				airFricBox.draw(window);
				wallFricBox.draw(window);
				packingXBox.draw(window);
				packingYBox.draw(window);
				packingAngleBox.draw(window);
				threadsBox.draw(window);

				particleCountBox_label.draw(window);
				particleVelBox_label.draw(window);
				airFricBox_label.draw(window);
				wallFricBox_label.draw(window);
				packingXBox_label.draw(window);
				packingYBox_label.draw(window);
				packingAngleBox_label.draw(window);
				threadsBox_label.draw(window);
			} else {
				renderer.render(solver);
			}
			window.display();
		}

		end_frame_time = std::chrono::high_resolution_clock::now();
		double millis = static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(end_frame_time - start_frame_time).count()) / 1000.;
		milli_accu += millis;
		frame++;
		if (frame % frame_avg == 0) {
			println("avg millis:", milli_accu / frame_avg);
			milli_accu = 0;
			//println("mean vel sq:", solver.getTotalVelSq() / solver.getNumParticles());
			//println("avg closest dist:", solver.getAvgClosestDist(1));
		}
		//println(solver.getPartVel(0));
		
		
	}

	return 0;
}
