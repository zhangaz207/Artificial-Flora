#ifndef LSYSTEMNODE_H
#define LSYSTEMNODE_H

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/random_number_generator.hpp>

#include "lsystem.h"
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/multi_mesh_instance3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>

namespace godot {

struct LeafProperties {
	Vector3 size = Vector3(0.5, 0.5, 0.5);
	Color color = Color(0.2, 0.8, 0.2); // Default green
	float rotation_degrees = 0.0f;
	float droop_degrees = 0.0f;
};

class LSystemNode : public Node3D {
	GDCLASS(LSystemNode, Node3D);

private:
	Ref<RandomNumberGenerator> rng;
	Ref<LSystem> lsystem;
	int64_t iterations = 0;
	int64_t current_iteration = 0;
	double time_accumulator = 0.0;
	double growth_interval = 1.0;
	
	// Materials
	Ref<StandardMaterial3D> pine_leaf_material;
	Ref<StandardMaterial3D> spruce_leaf_material;
	Ref<StandardMaterial3D> oak_leaf_material;
	Ref<StandardMaterial3D> willow_leaf_material;
	Ref<StandardMaterial3D> cactus_leaf_material;
	Ref<StandardMaterial3D> oak_apple_material;

	// Leaf properties for each tree type
	LeafProperties pine_leaf_props;
	LeafProperties spruce_leaf_props;
	LeafProperties oak_leaf_props;
	LeafProperties willow_leaf_props;
	LeafProperties cactus_leaf_props;
	LeafProperties oak_apple_props;

	// Branch mesh data
	Ref<PackedScene> branch_mesh;
	Ref<Mesh> branch_mesh_data;
	Ref<Mesh> leaf_mesh_data;
	Vector<Node *> mesh_instances;

	// Separate leaf transforms and counts for each tree type
	Vector<Transform3D> sun_leaf_transforms;
	int sun_leaf_count = 0;
	Vector<Transform3D> pine_leaf_transforms;
	int pine_leaf_count = 0;
	Vector<Transform3D> spruce_leaf_transforms;
	int spruce_leaf_count = 0;
	Vector<Transform3D> oak_leaf_transforms;
	int oak_leaf_count = 0;
	Vector<Transform3D> willow_leaf_transforms;
	int willow_leaf_count = 0;
	Vector<Transform3D> cactus_leaf_transforms;
	int cactus_leaf_count = 0;
	Vector<Transform3D> oak_apple_transforms;
	int oak_apple_count = 0;

	void setup_leaf_materials();
	void setup_leaf_properties();
	Ref<Mesh> create_leaf_mesh(const LeafProperties& props);
	Ref<Mesh> create_apple_mesh(const LeafProperties& props);
	Transform3D adjust_leaf_transform(const Transform3D& base_transform, const LeafProperties& props);

	bool render_pine = true;
	bool render_spruce = true;
	bool render_oak = true;
	bool render_willow = true;
	bool render_cactus = true;
	bool render_sun = false;
protected:
	static void _bind_methods();

public:
	LSystemNode();
	~LSystemNode();

	void _ready() override;
	void _process(double delta) override;
	void _notification(int p_what);

	void set_lsystem(const Ref<LSystem> &p_lsystem);
	Ref<LSystem> get_lsystem() const;

	void set_iterations(int64_t p_iterations);
	int64_t get_iterations() const;
	void set_growth_interval(double p_growth_interval);
	double get_growth_interval() const;

	void generate_and_draw(int64_t iteration);
	void clear_mesh();

	// Tree type rendering setters/getters
	void set_render_pine(bool p_render);
	bool get_render_pine() const;
	void set_render_spruce(bool p_render);
	bool get_render_spruce() const;
	void set_render_oak(bool p_render);
	bool get_render_oak() const;
	void set_render_willow(bool p_render);
	bool get_render_willow() const;
	void set_render_cactus(bool p_render);
	bool get_render_cactus() const;
	void set_render_sun(bool p_render);
	bool get_render_sun() const;
};

} // namespace godot

#endif // LSYSTEMNODE_H
