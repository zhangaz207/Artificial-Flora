#include "lsystemnode.h"
#include "Trees/Pine/pinesymbol.h"
#include "Trees/Pine/sprucesymbol.h"
#include "Trees/Pine/oaksymbol.h"
#include "Trees/Pine/willowsymbol.h"
#include "Trees/Pine/cactussymbol.h"
#include "Trees/sunSymbol.h"
#include <godot_cpp/classes/array_mesh.hpp>
#include <godot_cpp/classes/cylinder_mesh.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/multi_mesh.hpp>
#include <godot_cpp/classes/multi_mesh_instance3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/surface_tool.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

LSystemNode::LSystemNode() {
	rng.instantiate();
	rng->randomize();
	// Load the branch scene
	Ref<PackedScene> branch_scene = ResourceLoader::get_singleton()->load("res://Branch.glb");
	if (!branch_scene.is_valid()) {
		// print_line("Failed to load Branch.glb");
		return;
	}
	// print_line("Successfully loaded Branch.glb");

	Node *scene_root = branch_scene->instantiate();
	if (!scene_root) {
		// print_line("Failed to instantiate branch scene");
		return;
	}
	// print_line("Successfully instantiated branch scene");

	// Get the mesh from the first MeshInstance3D in the scene
	for (int i = 0; i < scene_root->get_child_count(); i++) {
		Node *child = scene_root->get_child(i);
		if (!child || !child->is_class("MeshInstance3D")) {
			continue;
		}

		MeshInstance3D *mesh_instance = Object::cast_to<MeshInstance3D>(child);
		if (!mesh_instance) {
			continue;
		}

		branch_mesh_data = mesh_instance->get_mesh();
		// print_line("Successfully extracted mesh from branch scene");
		break;
	}

	scene_root->queue_free();

	// Setup leaf properties and materials
	setup_leaf_properties();
	setup_leaf_materials();
}

LSystemNode::~LSystemNode() {}

void LSystemNode::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_lsystem", "lsystem"), &LSystemNode::set_lsystem);
	ClassDB::bind_method(D_METHOD("get_lsystem"), &LSystemNode::get_lsystem);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "lsystem", PROPERTY_HINT_RESOURCE_TYPE, "LSystem"), "set_lsystem",
			"get_lsystem");

	ClassDB::bind_method(D_METHOD("set_iterations", "iterations"), &LSystemNode::set_iterations);
	ClassDB::bind_method(D_METHOD("get_iterations"), &LSystemNode::get_iterations);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "iterations"), "set_iterations", "get_iterations");

	ClassDB::bind_method(D_METHOD("set_growth_interval", "growth_interval"), &LSystemNode::set_growth_interval);
	ClassDB::bind_method(D_METHOD("get_growth_interval"), &LSystemNode::get_growth_interval);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "growth_interval"), "set_growth_interval", "get_growth_interval");

	// Tree type render toggles
	ClassDB::bind_method(D_METHOD("set_render_pine", "render"), &LSystemNode::set_render_pine);
	ClassDB::bind_method(D_METHOD("get_render_pine"), &LSystemNode::get_render_pine);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "render_pine"), "set_render_pine", "get_render_pine");

	ClassDB::bind_method(D_METHOD("set_render_spruce", "render"), &LSystemNode::set_render_spruce);
	ClassDB::bind_method(D_METHOD("get_render_spruce"), &LSystemNode::get_render_spruce);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "render_spruce"), "set_render_spruce", "get_render_spruce");

	ClassDB::bind_method(D_METHOD("set_render_oak", "render"), &LSystemNode::set_render_oak);
	ClassDB::bind_method(D_METHOD("get_render_oak"), &LSystemNode::get_render_oak);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "render_oak"), "set_render_oak", "get_render_oak");

	ClassDB::bind_method(D_METHOD("set_render_willow", "render"), &LSystemNode::set_render_willow);
	ClassDB::bind_method(D_METHOD("get_render_willow"), &LSystemNode::get_render_willow);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "render_willow"), "set_render_willow", "get_render_willow");

	ClassDB::bind_method(D_METHOD("set_render_cactus", "render"), &LSystemNode::set_render_cactus);
	ClassDB::bind_method(D_METHOD("get_render_cactus"), &LSystemNode::get_render_cactus);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "render_cactus"), "set_render_cactus", "get_render_cactus");

	ClassDB::bind_method(D_METHOD("set_render_sun", "render"), &LSystemNode::set_render_sun);
	ClassDB::bind_method(D_METHOD("get_render_sun"), &LSystemNode::get_render_sun);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "render_sun"), "set_render_sun", "get_render_sun");
}

void LSystemNode::set_lsystem(const Ref<LSystem> &p_lsystem) { lsystem = p_lsystem; }

Ref<LSystem> LSystemNode::get_lsystem() const { return lsystem; }

void LSystemNode::set_iterations(int64_t p_iterations) {
	iterations = p_iterations;
	if (Engine::get_singleton()->is_editor_hint()) {
		generate_and_draw(iterations);
	}
}

int64_t LSystemNode::get_iterations() const { return iterations; }

void LSystemNode::set_growth_interval(double p_growth_interval) {
	growth_interval = p_growth_interval;
	if (Engine::get_singleton()->is_editor_hint()) {
		generate_and_draw(iterations);
	}
}

double LSystemNode::get_growth_interval() const { return growth_interval; }

// Tree type render toggles setters/getters
void LSystemNode::set_render_pine(bool p_render) { render_pine = p_render; generate_and_draw(iterations); }
bool LSystemNode::get_render_pine() const { return render_pine; }
void LSystemNode::set_render_spruce(bool p_render) { render_spruce = p_render; generate_and_draw(iterations); }
bool LSystemNode::get_render_spruce() const { return render_spruce; }
void LSystemNode::set_render_oak(bool p_render) { render_oak = p_render; generate_and_draw(iterations); }
bool LSystemNode::get_render_oak() const { return render_oak; }
void LSystemNode::set_render_willow(bool p_render) { render_willow = p_render; generate_and_draw(iterations); }
bool LSystemNode::get_render_willow() const { return render_willow; }
void LSystemNode::set_render_cactus(bool p_render) { render_cactus = p_render; generate_and_draw(iterations); }
bool LSystemNode::get_render_cactus() const { return render_cactus; }
void LSystemNode::set_render_sun(bool p_render) { render_sun = p_render; generate_and_draw(iterations); }
bool LSystemNode::get_render_sun() const { return render_sun; }

void LSystemNode::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		generate_and_draw(iterations);
	}
}

void LSystemNode::_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	time_accumulator += delta;
	if (time_accumulator >= growth_interval && current_iteration < iterations) {
		time_accumulator = 0.0f;
		current_iteration++;
		generate_and_draw(current_iteration);
	}
}

void LSystemNode::_notification(int p_what) {
	if (p_what == NOTIFICATION_ENTER_TREE) {
		// print_line("Entering tree...");
		if (Engine::get_singleton()->is_editor_hint()) {
			generate_and_draw(iterations);
		}
	}
}

void LSystemNode::setup_leaf_properties() {
	// Pine tree - needle-like leaves
	pine_leaf_props.size = Vector3(0.15, 0.4, 0.02);
	pine_leaf_props.color = Color(0.0, 0.4, 0.0); // Dark green
	pine_leaf_props.rotation_degrees = 45.0f;
	pine_leaf_props.droop_degrees = -15.0f;

	// Spruce tree - shorter, denser needles
	spruce_leaf_props.size = Vector3(0.1, 0.3, 0.02);
	spruce_leaf_props.color = Color(0.0, 0.35, 0.0); // Slightly darker green
	spruce_leaf_props.rotation_degrees = 60.0f;
	spruce_leaf_props.droop_degrees = -30.0f;

	// Oak tree - broad leaves
	oak_leaf_props.size = Vector3(0.4, 0.5, 0.02);
	oak_leaf_props.color = Color(0.2, 0.5, 0.1); // Rich green
	oak_leaf_props.rotation_degrees = 0.0f;
	oak_leaf_props.droop_degrees = -10.0f;

	// Willow tree - long, drooping leaves
	willow_leaf_props.size = Vector3(0.2, 0.6, 0.02);
	willow_leaf_props.color = Color(0.4, 0.6, 0.2); // Light green
	willow_leaf_props.rotation_degrees = 0.0f;
	willow_leaf_props.droop_degrees = -45.0f;

	// Cactus - currently unused but could be modified for spikes or flowers
	cactus_leaf_props.size = Vector3(0.1, 0.1, 0.02);
	cactus_leaf_props.color = Color(0.8, 0.2, 0.2); // Reddish for flowers
	cactus_leaf_props.rotation_degrees = 0.0f;
	cactus_leaf_props.droop_degrees = 0.0f;

	// Oak apples - round, red fruits
	oak_apple_props.size = Vector3(0.15, 0.15, 0.15); // More spherical
	oak_apple_props.color = Color(0.8, 0.1, 0.1); // Red apple color
	oak_apple_props.rotation_degrees = 0.0f;
	oak_apple_props.droop_degrees = -20.0f; // Apples hang down
}

void LSystemNode::setup_leaf_materials() {
	// Create materials for each tree type
	pine_leaf_material.instantiate();
	pine_leaf_material->set_albedo(pine_leaf_props.color);
	pine_leaf_material->set_metallic(0.0);
	pine_leaf_material->set_roughness(1.0);
	pine_leaf_material->set_transparency(StandardMaterial3D::TRANSPARENCY_ALPHA);
	pine_leaf_material->set_cull_mode(StandardMaterial3D::CULL_DISABLED);

	spruce_leaf_material.instantiate();
	spruce_leaf_material->set_albedo(spruce_leaf_props.color);
	spruce_leaf_material->set_metallic(0.0);
	spruce_leaf_material->set_roughness(1.0);
	spruce_leaf_material->set_transparency(StandardMaterial3D::TRANSPARENCY_ALPHA);
	spruce_leaf_material->set_cull_mode(StandardMaterial3D::CULL_DISABLED);

	oak_leaf_material.instantiate();
	oak_leaf_material->set_albedo(oak_leaf_props.color);
	oak_leaf_material->set_metallic(0.0);
	oak_leaf_material->set_roughness(1.0);
	oak_leaf_material->set_transparency(StandardMaterial3D::TRANSPARENCY_ALPHA);
	oak_leaf_material->set_cull_mode(StandardMaterial3D::CULL_DISABLED);

	willow_leaf_material.instantiate();
	willow_leaf_material->set_albedo(willow_leaf_props.color);
	willow_leaf_material->set_metallic(0.0);
	willow_leaf_material->set_roughness(1.0);
	willow_leaf_material->set_transparency(StandardMaterial3D::TRANSPARENCY_ALPHA);
	willow_leaf_material->set_cull_mode(StandardMaterial3D::CULL_DISABLED);

	cactus_leaf_material.instantiate();
	cactus_leaf_material->set_albedo(cactus_leaf_props.color);
	cactus_leaf_material->set_metallic(0.0);
	cactus_leaf_material->set_roughness(1.0);
	cactus_leaf_material->set_transparency(StandardMaterial3D::TRANSPARENCY_ALPHA);
	cactus_leaf_material->set_cull_mode(StandardMaterial3D::CULL_DISABLED);

	oak_apple_material.instantiate();
	oak_apple_material->set_albedo(oak_apple_props.color);
	oak_apple_material->set_metallic(0.0);
	oak_apple_material->set_roughness(0.3); // Shiny apples
	oak_apple_material->set_transparency(StandardMaterial3D::TRANSPARENCY_ALPHA);
	oak_apple_material->set_cull_mode(StandardMaterial3D::CULL_DISABLED);
}

Ref<Mesh> LSystemNode::create_leaf_mesh(const LeafProperties& props) {
	// Parameters
	float base_radius = props.size.x * 0.5f;
	float height = props.size.y;
	int radial_segments = 12;

	Ref<SurfaceTool> st;
	st.instantiate();
	st->begin(Mesh::PRIMITIVE_TRIANGLES);

	Vector3 tip(0, height, 0);
	// Generate base circle points
	Vector<Vector3> base_points;
	for (int i = 0; i < radial_segments; ++i) {
		float theta = Math_TAU * float(i) / float(radial_segments);
		base_points.push_back(Vector3(base_radius * Math::cos(theta), 0, base_radius * Math::sin(theta)));
	}

	// Side triangles (tip to base)
	for (int i = 0; i < radial_segments; ++i) {
		int next = (i + 1) % radial_segments;
		Vector3 p0 = base_points[i];
		Vector3 p1 = base_points[next];
		// Triangle: tip, p1, p0 (counter-clockwise)
		Vector3 normal0 = ((tip - p1).cross(p0 - p1)).normalized();
		st->set_normal(normal0);
		st->add_vertex(tip);
		st->set_normal(normal0);
		st->add_vertex(p1);
		st->set_normal(normal0);
		st->add_vertex(p0);
	}

	// Base cap (optional, can be omitted for leaves)
	// Center point
	Vector3 base_center(0, 0, 0);
	Vector3 base_normal(0, -1, 0);
	for (int i = 0; i < radial_segments; ++i) {
		int next = (i + 1) % radial_segments;
		// Triangle: base_center, p1, p0 (counter-clockwise when looking from below)
		st->set_normal(base_normal);
		st->add_vertex(base_center);
		st->set_normal(base_normal);
		st->add_vertex(base_points[next]);
		st->set_normal(base_normal);
		st->add_vertex(base_points[i]);
	}

	Ref<ArrayMesh> mesh = st->commit();
	return mesh;
}

Ref<Mesh> LSystemNode::create_apple_mesh(const LeafProperties& props) {
	// Parameters for spherical apple
	float radius = props.size.x * 0.5f;
	int radial_segments = 12;
	int ring_segments = 8;

	Ref<SurfaceTool> st;
	st.instantiate();
	st->begin(Mesh::PRIMITIVE_TRIANGLES);

	// Generate vertices for a sphere
	Vector<Vector3> vertices;
	Vector<Vector3> normals;
	
	for (int ring = 0; ring <= ring_segments; ++ring) {
		float phi = Math_PI * float(ring) / float(ring_segments);
		float y = radius * Math::cos(phi);
		float ring_radius = radius * Math::sin(phi);
		
		for (int radial = 0; radial <= radial_segments; ++radial) {
			float theta = Math_TAU * float(radial) / float(radial_segments);
			float x = ring_radius * Math::cos(theta);
			float z = ring_radius * Math::sin(theta);
			
			Vector3 vertex(x, y, z);
			Vector3 normal = vertex.normalized();
			
			vertices.push_back(vertex);
			normals.push_back(normal);
		}
	}

	// Generate triangles
	for (int ring = 0; ring < ring_segments; ++ring) {
		for (int radial = 0; radial < radial_segments; ++radial) {
			int current = ring * (radial_segments + 1) + radial;
			int next = current + 1;
			int current_next_ring = (ring + 1) * (radial_segments + 1) + radial;
			int next_next_ring = current_next_ring + 1;
			
			// First triangle
			st->set_normal(normals[current]);
			st->add_vertex(vertices[current]);
			st->set_normal(normals[next]);
			st->add_vertex(vertices[next]);
			st->set_normal(normals[current_next_ring]);
			st->add_vertex(vertices[current_next_ring]);
			
			// Second triangle
			st->set_normal(normals[next]);
			st->add_vertex(vertices[next]);
			st->set_normal(normals[next_next_ring]);
			st->add_vertex(vertices[next_next_ring]);
			st->set_normal(normals[current_next_ring]);
			st->add_vertex(vertices[current_next_ring]);
		}
	}

	Ref<ArrayMesh> mesh = st->commit();
	return mesh;
}

Transform3D LSystemNode::adjust_leaf_transform(const Transform3D& base_transform, const LeafProperties& props) {
	Transform3D adjusted = base_transform;
	
	// Apply rotation
	float random_rotation = rng->randf_range(0.0f, 360.0f);
	adjusted.basis = adjusted.basis.rotated(Vector3(0, 1, 0), Math::deg_to_rad(random_rotation));
	
	// Apply droop
	float random_droop = rng->randf_range(props.droop_degrees - 25.0f, props.droop_degrees + 25.0f);
	adjusted.basis = adjusted.basis.rotated(Vector3(1, 0, 0), Math::deg_to_rad(random_droop));
	
	return adjusted;
}

void LSystemNode::generate_and_draw(int64_t iteration) {
	// print_line("Starting generate_and_draw");
	// print_line("Render flags - Pine: ", render_pine, ", Spruce: ", render_spruce, ", Oak: ", render_oak, ", Willow: ", render_willow, ", Cactus: ", render_cactus, ", Sun: ", render_sun);

	// Clear existing mesh instances
	clear_mesh();

	// Clear all leaf transforms and counts
	sun_leaf_transforms.clear();
	sun_leaf_count = 0;
	pine_leaf_transforms.clear();
	pine_leaf_count = 0;
	spruce_leaf_transforms.clear();
	spruce_leaf_count = 0;
	oak_leaf_transforms.clear();
	oak_leaf_count = 0;
	willow_leaf_transforms.clear();
	willow_leaf_count = 0;
	cactus_leaf_transforms.clear();
	cactus_leaf_count = 0;
	oak_apple_transforms.clear();
	oak_apple_count = 0;

	if (lsystem.is_null()) {
		// print_line("LSystem is null. Skipping generation.");
		return;
	}

	// Generate instructions for all tree types
	Symbol::Symbols pine_instructions = render_pine ? lsystem->generate<PineSymbol>(iteration) : Symbol::Symbols();
	Symbol::Symbols spruce_instructions = render_spruce ? lsystem->generate<SpruceSymbol>(iteration) : Symbol::Symbols();
	Symbol::Symbols oak_instructions = render_oak ? lsystem->generate<OakSymbol>(iteration) : Symbol::Symbols();
	Symbol::Symbols willow_instructions = render_willow ? lsystem->generate<WillowSymbol>(iteration) : Symbol::Symbols();
	Symbol::Symbols cactus_instructions = render_cactus ? lsystem->generate<CactusSymbol>(iteration) : Symbol::Symbols();
	Symbol::Symbols sun_instructions = render_sun ? lsystem->generate<SunSymbol>(iteration) : Symbol::Symbols();

	// print_line("Generated instructions count - Pine: ", pine_instructions.size(), ", Spruce: ", spruce_instructions.size(), ", Oak: ", oak_instructions.size(), ", Willow: ", willow_instructions.size(), ", Cactus: ", cactus_instructions.size(), ", Sun: ", sun_instructions.size());

	// Create MultiMesh for branches
	Ref<MultiMesh> branch_multi_mesh;
	branch_multi_mesh.instantiate();
	branch_multi_mesh->set_transform_format(MultiMesh::TRANSFORM_3D);
	if (branch_mesh_data.is_valid()) {
		// print_line("Using branch mesh data");
		branch_multi_mesh->set_mesh(branch_mesh_data);
	} else {
		// print_line("Using fallback cylinder mesh");
		// Fallback to cylinder if branch mesh is not available
		Ref<CylinderMesh> cylinder_mesh;
		cylinder_mesh.instantiate();
		cylinder_mesh->set_bottom_radius(0.01);
		cylinder_mesh->set_top_radius(0.05);
		cylinder_mesh->set_height(1.0);
		cylinder_mesh->set_radial_segments(6);
		branch_multi_mesh->set_mesh(cylinder_mesh);
	}

	// Create MultiMesh for leaves with different properties for each tree type
	Ref<MultiMesh> pine_leaf_mesh;
	Ref<MultiMesh> spruce_leaf_mesh;
	Ref<MultiMesh> oak_leaf_mesh;
	Ref<MultiMesh> willow_leaf_mesh;
	Ref<MultiMesh> cactus_leaf_mesh;
	Ref<MultiMesh> oak_apple_mesh;

	pine_leaf_mesh.instantiate();
	spruce_leaf_mesh.instantiate();
	oak_leaf_mesh.instantiate();
	willow_leaf_mesh.instantiate();
	cactus_leaf_mesh.instantiate();
	oak_apple_mesh.instantiate();

	pine_leaf_mesh->set_transform_format(MultiMesh::TRANSFORM_3D);
	spruce_leaf_mesh->set_transform_format(MultiMesh::TRANSFORM_3D);
	oak_leaf_mesh->set_transform_format(MultiMesh::TRANSFORM_3D);
	willow_leaf_mesh->set_transform_format(MultiMesh::TRANSFORM_3D);
	cactus_leaf_mesh->set_transform_format(MultiMesh::TRANSFORM_3D);
	oak_apple_mesh->set_transform_format(MultiMesh::TRANSFORM_3D);

	pine_leaf_mesh->set_mesh(create_leaf_mesh(pine_leaf_props));
	spruce_leaf_mesh->set_mesh(create_leaf_mesh(spruce_leaf_props));
	oak_leaf_mesh->set_mesh(create_leaf_mesh(oak_leaf_props));
	willow_leaf_mesh->set_mesh(create_leaf_mesh(willow_leaf_props));
	cactus_leaf_mesh->set_mesh(create_leaf_mesh(cactus_leaf_props));
	oak_apple_mesh->set_mesh(create_apple_mesh(oak_apple_props));

	// Pre-allocate transforms vector for all trees
	Vector<Transform3D> branch_transforms;
	Vector<Transform3D> leaf_transforms;
	branch_transforms.resize(pine_instructions.size() + spruce_instructions.size() + oak_instructions.size() + willow_instructions.size() + cactus_instructions.size()+ sun_instructions.size());
	leaf_transforms.resize(pine_instructions.size() + spruce_instructions.size() + oak_instructions.size() + willow_instructions.size() + cactus_instructions.size()+ sun_instructions.size());

	int branch_count = 0;
	int leaf_count = 0;
	const double step = 1.0;
	const double angle = 25.0f;

	// Process pine tree
	List<Transform3D> pine_stack;
	Transform3D pine_transform;
	List<Vector3> pine_scale_stack;
	Vector3 pine_scale = Vector3(2, 2, 1.5);
	pine_transform.origin = Vector3(0, -0.05, 0); // Center, on ground
	pine_transform.basis = Basis();

	// Process spruce tree
	List<Transform3D> spruce_stack;
	Transform3D spruce_transform;
	List<Vector3> spruce_scale_stack;
	Vector3 spruce_scale = Vector3(2, 2, 1.5);
	spruce_transform.origin = Vector3(20 * cos(0), -0.05, 20 * sin(0)); // First point of pentagon, on ground
	spruce_transform.basis = Basis();

	// Process oak tree
	List<Transform3D> oak_stack;
	Transform3D oak_transform;
	List<Vector3> oak_scale_stack;
	Vector3 oak_scale = Vector3(2, 2, 1.5);
	oak_transform.origin = Vector3(30, 8.0, 30); // Move oak to top of Hill2
	oak_transform.basis = Basis();

	// Process willow tree
	List<Transform3D> willow_stack;
	Transform3D willow_transform;
	List<Vector3> willow_scale_stack;
	Vector3 willow_scale = Vector3(2, 2, 1.5);
	willow_transform.origin = Vector3(20 * cos(4 * Math_PI / 5), 0, 20 * sin(4 * Math_PI / 5)); // Third point
	willow_transform.basis = Basis();

	// Process cactus tree
	List<Transform3D> cactus_stack;
	Transform3D cactus_transform;
	List<Vector3> cactus_scale_stack;
	Vector3 cactus_scale = Vector3(2, 2, 1.5);
	cactus_transform.origin = Vector3(20 * cos(6 * Math_PI / 5), 0, 20 * sin(6 * Math_PI / 5)); // Fourth point
	cactus_transform.basis = Basis();

	// Process pine tree
	List<Transform3D> sun_stack;
	Transform3D sun_transform;
    List<Vector3> sun_scale_stack;
	Vector3 sun_scale = Vector3(2, 2, 1.5);
	sun_transform.origin = Vector3(20, 0, 30); // Start at a visible location
	sun_transform.basis = Basis();


	// Helper function to process instructions
	auto process_instructions = [&](const Symbol::Symbols& instructions, Transform3D& transform, List<Transform3D>& stack, Vector3& scale, List<Vector3> scale_stack, int& branch_count, bool apply_hill_to_base, const String& tree_type) {
		// Calculate height based on distance from center for hill effect
		float distance_from_center = transform.origin.length();
		float hill_height = 2.0 * exp(-distance_from_center * distance_from_center / 200.0); // Gaussian hill
		// Only apply hill_height if it's above ground level
		if (apply_hill_to_base) {
			transform.origin.y = MAX(hill_height, -0.05);
		} else {
			transform.origin.y = -0.05; // Always ground level for base
		}

		// Angle tracking variables
		float current_yaw = 0.0f;
		float current_pitch = 0.0f;
		float current_roll = 0.0f;

		bool is_first_segment = true;
		for (int64_t i = 0; i < instructions.size(); i++) {
			Ref<Symbol> c = instructions[i];

			if (c->get_name() == "F" || c->get_name() == "Q") {
				Vector3 start = transform.origin;
				Vector3 dir = transform.basis.get_column(Vector3::AXIS_Y).normalized();
                if (tree_type == "sun") {
                    Ref<SunSymbol> sun_sym = Object::cast_to<SunSymbol>(instructions[i]);
                    if (sun_sym.is_valid() && sun_sym->get_name() == "F" || c->get_name() == "Q") {
                        dir = sun_sym->get_current_direction().normalized();
                    }
                }
				Vector3 end = start + dir * step * scale.z;

				Transform3D branch_transform;
				branch_transform.origin = (start + end) * 0.5;

				Basis basis = Basis();
				basis = basis.scaled(Vector3(step, step, step));
				basis = basis.scaled(scale);

				if (dir.is_equal_approx(Vector3(0, 1, 0))) {
					basis = basis.rotated(Vector3(1, 0, 0), -Math_PI / 2);
				} else if (dir.is_equal_approx(Vector3(0, -1, 0))) {
					basis = basis.rotated(Vector3(1, 0, 0), Math_PI / 2);
				} else {
					basis = basis.rotated(Vector3(1, 0, 0), -Math_PI / 2);
					Vector3 axis = Vector3(0, 1, 0).cross(dir).normalized();
					float angle = Vector3(0, 1, 0).angle_to(dir);
					basis = Basis(axis, angle) * basis;
				}

				branch_transform.basis = basis;
				branch_transforms.write[branch_count] = branch_transform;
				branch_count++;

				// For the first segment, keep at ground level for pine/spruce
				if (is_first_segment && !apply_hill_to_base) {
					end.y = -0.05;
				}
				transform.origin = end;
				is_first_segment = false;
			} else if (c->get_name() == "L") {
				// Create a leaf at the current position
				Transform3D leaf_transform;
				leaf_transform.origin = transform.origin;
				Basis leaf_basis = transform.basis;

				// Determine which tree type we're processing and use appropriate properties
				if (dynamic_cast<PineSymbol*>(c.ptr())) {
					leaf_transform = adjust_leaf_transform(leaf_transform, pine_leaf_props);
					pine_leaf_transforms.push_back(leaf_transform);
					pine_leaf_count++;
				} else if (dynamic_cast<SunSymbol*>(c.ptr())) {
					leaf_transform = adjust_leaf_transform(leaf_transform, pine_leaf_props);
					sun_leaf_transforms.push_back(leaf_transform);
					sun_leaf_count++;
				} else if (dynamic_cast<SpruceSymbol*>(c.ptr())) {
					leaf_transform = adjust_leaf_transform(leaf_transform, spruce_leaf_props);
					spruce_leaf_transforms.push_back(leaf_transform);
					spruce_leaf_count++;
				} else if (dynamic_cast<OakSymbol*>(c.ptr())) {
					leaf_transform = adjust_leaf_transform(leaf_transform, oak_leaf_props);
					oak_leaf_transforms.push_back(leaf_transform);
					oak_leaf_count++;
				} else if (dynamic_cast<WillowSymbol*>(c.ptr())) {
					leaf_transform = adjust_leaf_transform(leaf_transform, willow_leaf_props);
					willow_leaf_transforms.push_back(leaf_transform);
					willow_leaf_count++;
				} else if (dynamic_cast<CactusSymbol*>(c.ptr())) {
					leaf_transform = adjust_leaf_transform(leaf_transform, cactus_leaf_props);
					cactus_leaf_transforms.push_back(leaf_transform);
					cactus_leaf_count++;
				}
			} else if (c->get_name() == "A") {
				// Create an apple at the current position (only for oak trees)
				if (dynamic_cast<OakSymbol*>(c.ptr())) {
					Transform3D apple_transform;
					apple_transform.origin = transform.origin;
					apple_transform.origin.y -= 0.15; // Move apple down to prevent clipping with leaves
					apple_transform = adjust_leaf_transform(apple_transform, oak_apple_props);
					oak_apple_transforms.push_back(apple_transform);
					oak_apple_count++;
				}
			} else if (c->get_name() == "+") {
				transform.basis = transform.basis.rotated(Vector3(0, 0, 1), Math::deg_to_rad(angle));
			} else if (c->get_name() == "-") {
				transform.basis = transform.basis.rotated(Vector3(0, 0, 1), Math::deg_to_rad(-angle));
			} else if (c->get_name() == "*") {
				scale.x *= 0.8;
				scale.y *= 0.8;
				scale.z *= 0.9;
			} else if (c->get_name() == "&") {
				transform.basis = transform.basis.rotated(Vector3(1, 0, 0), Math::deg_to_rad(angle));
			} else if (c->get_name() == "^") {
				transform.basis = transform.basis.rotated(Vector3(1, 0, 0), Math::deg_to_rad(-angle));
			} else if (c->get_name() == "\\") {
				transform.basis = transform.basis.rotated(Vector3(0, 1, 0), Math::deg_to_rad(angle));
			} else if (c->get_name() == "/") {
				transform.basis = transform.basis.rotated(Vector3(0, 1, 0), Math::deg_to_rad(-angle));
			} else if (c->get_name() == "|") {
				transform.basis = transform.basis.rotated(Vector3(0, 1, 0), Math::deg_to_rad(180.0f));
			} else if (c->get_name() == "[") {
				stack.push_back(transform);
				scale_stack.push_back(scale);
			} else if (c->get_name() == "]") {
				if (!stack.is_empty()) {
					transform = stack.back()->get();
					stack.pop_back();
				}
				if (!scale_stack.is_empty()) {
					scale = scale_stack.back()->get();
					scale_stack.pop_back();
				}
			}
		}
	};

	// Process all trees
    if (render_pine) process_instructions(pine_instructions, pine_transform, pine_stack, pine_scale, pine_scale_stack, branch_count, false, "pine"); // Don't apply hill to base
	if (render_spruce) process_instructions(spruce_instructions, spruce_transform, spruce_stack, spruce_scale, spruce_scale_stack, branch_count, false, "spruce"); // Don't apply hill to base
	if (render_oak) process_instructions(oak_instructions, oak_transform, oak_stack, oak_scale, oak_scale_stack, branch_count, true, "oak");
	if (render_willow) process_instructions(willow_instructions, willow_transform, willow_stack, willow_scale, willow_scale_stack, branch_count, true, "willow");
	if (render_cactus) process_instructions(cactus_instructions, cactus_transform, cactus_stack, cactus_scale, cactus_scale_stack, branch_count, true, "cactus");
	if (render_sun) process_instructions(sun_instructions, sun_transform, sun_stack, sun_scale, sun_scale_stack, branch_count, false, "sun");



	if (branch_count > 0) {
		// print_line("Creating branch MultiMeshInstance3D with ", branch_count, " instances");
		branch_multi_mesh->set_instance_count(branch_count);
		for (int i = 0; i < branch_count; i++) {
			branch_multi_mesh->set_instance_transform(i, branch_transforms[i]);
		}

		MultiMeshInstance3D *branch_instance = memnew(MultiMeshInstance3D);
		branch_instance->set_multimesh(branch_multi_mesh);
		add_child(branch_instance);
		mesh_instances.push_back(branch_instance);
	}

	// Create instances for each tree type's leaves
	auto create_leaf_instance = [&](Ref<MultiMesh>& mesh, Vector<Transform3D>& transforms, int count, Ref<StandardMaterial3D>& material, const char* type_name) {
		if (count > 0) {
			// print_line(String("Creating ") + type_name + " leaf MultiMeshInstance3D with " + String::num(count) + " instances");
			mesh->set_instance_count(count);
			for (int i = 0; i < count; i++) {
				mesh->set_instance_transform(i, transforms[i]);
			}
			mesh->get_mesh()->surface_set_material(0, material);
			MultiMeshInstance3D *instance = memnew(MultiMeshInstance3D);
			instance->set_multimesh(mesh);
			add_child(instance);
			mesh_instances.push_back(instance);
		}
	};

	create_leaf_instance(pine_leaf_mesh, pine_leaf_transforms, pine_leaf_count, pine_leaf_material, "pine");
	create_leaf_instance(spruce_leaf_mesh, spruce_leaf_transforms, spruce_leaf_count, spruce_leaf_material, "spruce");
	create_leaf_instance(oak_leaf_mesh, oak_leaf_transforms, oak_leaf_count, oak_leaf_material, "oak");
	create_leaf_instance(willow_leaf_mesh, willow_leaf_transforms, willow_leaf_count, willow_leaf_material, "willow");
	create_leaf_instance(cactus_leaf_mesh, cactus_leaf_transforms, cactus_leaf_count, cactus_leaf_material, "cactus");
	create_leaf_instance(pine_leaf_mesh, sun_leaf_transforms, sun_leaf_count, pine_leaf_material, "cactus");
	create_leaf_instance(oak_apple_mesh, oak_apple_transforms, oak_apple_count, oak_apple_material, "oak apple");
}

void LSystemNode::clear_mesh() {
	for (Node *child : mesh_instances) {
		child->queue_free();
	}
	mesh_instances.clear();
}
