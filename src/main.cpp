#include <vq/core/Resource.hpp>
#include <vq/graphics/geometry/Geometry.hpp>
#include <vq/graphics/renderer/Renderer.hpp>
#include <vq/graphics/scene_graph/GeometryNode.hpp>
#include <vq/graphics/scene_graph/Scene.hpp>
#include <vq/io/Window.hpp>

int main(void) {
    vq::io::Window window({"Filtering After Shading"});
    window.make_current();

    vq::graphics::scene_graph::Scene scene;
    vq::graphics::renderer::Renderer renderer;

    auto resource_manager = vq::core::ResourceManager::get_instance();
    resource_manager.load_resource<vq::graphics::geometry::Geometry>(
        "test_geometry");

    auto test_geometry_handle =
        resource_manager.get_resource<vq::graphics::geometry::Geometry>(
            "test_geometry");

    test_geometry_handle.get()
        .set_attribute<vq::graphics::geometry::Geometry::Attribute::POSITION>(
            {-0.5, -0.5, 0.0, //
             0.5, -0.5, 0.0,  //
             0.0, 0.5, 0.0});
    test_geometry_handle.get()
        .set_attribute<vq::graphics::geometry::Geometry::Attribute::NORMAL>(
            {0.0, 0.0, 1.0, //
             0.0, 0.0, 1.0, //
             0.0, 0.0, 1.0});
    test_geometry_handle.get()
        .set_attribute<
            vq::graphics::geometry::Geometry::Attribute::TEXTURE_COORDINATE>(
            {0.0, 0.0, //
             1.0, 0.0, //
             0.5, 1.0});
    test_geometry_handle.get().set_indices({0, 1, 2});

    scene.get_root_node()->attach_child(
        new vq::graphics::scene_graph::GeometryNode(
            std::move(test_geometry_handle), "test_node_1"));

    while (!window.should_close()) {
        window.update();
        renderer.render(scene);
    }
    window.close();
}
