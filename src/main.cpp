#include <string>
#include <vq/core/resource/ResourceManager.hpp>
#include <vq/graphics/geometry/Geometry.hpp>
#include <vq/graphics/material/PhysicalMaterial.hpp>
#include <vq/graphics/renderer/Renderer.hpp>
#include <vq/graphics/scene_graph/CameraTransformNode.hpp>
#include <vq/graphics/scene_graph/GeometryNode.hpp>
#include <vq/graphics/scene_graph/Scene.hpp>
#include <vq/graphics/scene_graph/WorldTransformNode.hpp>
#include <vq/graphics/texture/Texture2D.hpp>
#include <vq/graphics/transform/PerspectiveProjectionTransform.hpp>
#include <vq/io/Window.hpp>

/*----------------------------------------------------------------------------*/

static const std::string s_base_resource_path = FAS_RESOURCE_PATH;

/*----------------------------------------------------------------------------*/

class WindowMouseHandler
    : public vq::core::event::EventHandler<vq::io::MouseDragEvent> {
  public:
    WindowMouseHandler(vq::graphics::scene_graph::CameraTransformNode<
                       vq::graphics::transform::PerspectiveProjectionTransform>&
                           camera_transform_node)
        : m_camera_transform_node(camera_transform_node) {}

    void handle(vq::io::MouseDragEvent& event) noexcept override {
        auto& view_transform = m_camera_transform_node.get_view_transform();
        auto& view_rotation  = view_transform.get_rotate_transform();
        view_rotation.rotate_on_axis_degrees(0.05f * event.y_position_delta,
                                             view_transform.get_right_vector());
        view_rotation.rotate_on_axis_degrees(
            0.05f * event.x_position_delta,
            vq::graphics::transform::ITransform::s_world_up);
        event.set_handled();
    }

  private:
    vq::graphics::scene_graph::CameraTransformNode<
        vq::graphics::transform::PerspectiveProjectionTransform>&
        m_camera_transform_node;
};

/*----------------------------------------------------------------------------*/

int main(void) {
    vq::io::Window window({"Filtering After Shading"});
    window.make_current();

    auto& resource_manager =
        vq::core::resource::ResourceManager::get_instance();
    resource_manager.load_resource<vq::graphics::geometry::Geometry>(
        "test_geometry");
    resource_manager.load_resource<vq::graphics::texture::Texture2D>(
        "brick_albedo", s_base_resource_path + "textures/brick_albedo.jpg");
    resource_manager.load_resource<vq::graphics::texture::Texture2D>(
        "brick_metallic", s_base_resource_path + "textures/brick_metallic.jpg");
    resource_manager.load_resource<vq::graphics::texture::Texture2D>(
        "brick_normal", s_base_resource_path + "textures/brick_normal.jpg");
    resource_manager.load_resource<vq::graphics::texture::Texture2D>(
        "brick_roughness",
        s_base_resource_path + "textures/brick_roughness.jpg");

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

    vq::graphics::material::PhysicalMaterial brick_material(
        "brick_albedo", "brick_normal", "brick_metallic", "brick_roughness");

    vq::graphics::scene_graph::Scene scene;
    vq::graphics::renderer::Renderer renderer;

    auto geometry_node = new vq::graphics::scene_graph::GeometryNode(
        std::move(test_geometry_handle), "geometry_node");

    auto world_transform_node =
        new vq::graphics::scene_graph::WorldTransformNode(
            "world_transform_node");
    world_transform_node->get_translate_transform().translate_on_axis(
        10.0f, vq::graphics::transform::ITransform::s_world_front);

    auto camera_transform_node =
        new vq::graphics::scene_graph::CameraTransformNode<
            vq::graphics::transform::PerspectiveProjectionTransform>(
            "camera_transform_node", 40.0f, 100.0f, 0.1f,
            window.get_specification().width /
                static_cast<float>(window.get_specification().height));

    world_transform_node->attach_child(geometry_node);
    camera_transform_node->attach_child(world_transform_node);
    scene.get_root_node()->attach_child(camera_transform_node);

    WindowMouseHandler mouse_handler(*camera_transform_node);
    window.attach_event_handler(mouse_handler);

    while (!window.should_close()) {
        window.update();
        renderer.render(scene);
        world_transform_node->get_rotate_transform().rotate_euler_degrees(
            {0.0, 0.01, 0.0});
    }
    window.close();
}

/*----------------------------------------------------------------------------*/
