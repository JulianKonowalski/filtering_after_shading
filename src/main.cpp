#include <string>
#include <vq/core/resource/ResourceManager.hpp>
#include <vq/graphics/camera/PerspectiveCamera.hpp>
#include <vq/graphics/geometry/Geometry.hpp>
#include <vq/graphics/material/PhysicalMaterial.hpp>
#include <vq/graphics/renderer/Renderer.hpp>
#include <vq/graphics/scene_graph/GeometryNode.hpp>
#include <vq/graphics/scene_graph/Scene.hpp>
#include <vq/graphics/scene_graph/WorldTransformNode.hpp>
#include <vq/graphics/shader/Shader.hpp>
#include <vq/graphics/texture/Texture2D.hpp>
#include <vq/graphics/transform/PerspectiveProjectionTransform.hpp>
#include <vq/io/Window.hpp>

/*----------------------------------------------------------------------------*/

#ifndef FAS_RESOURCE_PATH
#define FAS_RESOURCE_PATH ""
#endif

/*----------------------------------------------------------------------------*/

static const std::string s_base_resource_path = FAS_RESOURCE_PATH;

/*----------------------------------------------------------------------------*/

class WindowKeyHandler
    : public vq::core::event::EventHandler<vq::io::KeyEvent> {
  public:
    void handle(vq::io::KeyEvent& event) noexcept override {
        if (event.key == 82 && event.action == 1) { // R key on press
            vq::core::resource::ResourceManager::get_instance()
                .get_resource<vq::graphics::shader::Shader>("pbr_master_shader")
                .get()
                .reload();
        }
    }
};

class WindowMouseHandler
    : public vq::core::event::EventHandler<vq::io::MouseDragEvent> {
  public:
    WindowMouseHandler(vq::graphics::camera::ICamera& camera)
        : m_camera(camera) {}

    void handle(vq::io::MouseDragEvent& event) noexcept override {
        auto& view_rotation = m_camera.get_rotate_transform();
        view_rotation.rotate_on_axis_degrees(
            0.05f * event.y_position_delta,
            m_camera.get_view_transform().get_right_vector());
        view_rotation.rotate_on_axis_degrees(
            0.05f * event.x_position_delta,
            vq::graphics::transform::ITransform::s_world_up);
        event.set_handled();
    }

  private:
    vq::graphics::camera::ICamera& m_camera;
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
    resource_manager.load_resource<vq::graphics::texture::Texture2D>(
        "brick_ambient_occlusion",
        s_base_resource_path + "textures/brick_ambient_occlusion.jpg");

    auto test_geometry_handle =
        resource_manager.get_resource<vq::graphics::geometry::Geometry>(
            "test_geometry");

    test_geometry_handle.get()
        .set_attribute<vq::graphics::geometry::Geometry::Attribute::POSITION>(
            {-1.0, -1.0, 0.0, //
             1.0, -1.0, 0.0,  //
             1.0, 1.0, 0.0,   //
             -1.0, 1.0, 0.0});
    test_geometry_handle.get()
        .set_attribute<vq::graphics::geometry::Geometry::Attribute::NORMAL>(
            {0.0, 0.0, 1.0, //
             0.0, 0.0, 1.0, //
             0.0, 0.0, 1.0, //
             0.0, 0.0, 1.0});
    test_geometry_handle.get()
        .set_attribute<vq::graphics::geometry::Geometry::Attribute::TANGENT>(
            {1.0, 0.0, 0.0, //
             1.0, 0.0, 0.0, //
             1.0, 0.0, 0.0, //
             1.0, 0.0, 0.0});
    test_geometry_handle.get()
        .set_attribute<vq::graphics::geometry::Geometry::Attribute::BITANGENT>(
            {0.0, 1.0, 0.0, //
             0.0, 1.0, 0.0, //
             0.0, 1.0, 0.0, //
             0.0, 1.0, 0.0});
    test_geometry_handle.get()
        .set_attribute<
            vq::graphics::geometry::Geometry::Attribute::TEXTURE_COORDINATE>(
            {0.0, 0.0, //
             1.0, 0.0, //
             1.0, 1.0, //
             0.0, 1.0});
    test_geometry_handle.get().set_indices({0, 1, 2, 0, 2, 3});

    vq::graphics::material::PhysicalMaterial brick_material(
        "brick_albedo", "brick_normal", "brick_metallic", "brick_roughness",
        "brick_ambient_occlusion");
    vq::graphics::scene_graph::GeometryNode geometry_node(
        std::move(test_geometry_handle), brick_material, "geometry_node");
    vq::graphics::scene_graph::WorldTransformNode world_transform_node(
        "world_transform_node");

    vq::graphics::scene_graph::Scene scene;
    vq::graphics::camera::PerspectiveCamera camera;
    vq::graphics::renderer::Renderer renderer;

    WindowKeyHandler key_handler;
    WindowMouseHandler mouse_handler(camera);
    window.attach_event_handler(key_handler);
    window.attach_event_handler(mouse_handler);

    auto& projection_transform = camera.get_projection_transform();
    reinterpret_cast<vq::graphics::transform::PerspectiveProjectionTransform&>(
        projection_transform)
        .set_viewport_aspect_ratio(
            static_cast<float>(window.get_specification().width) /
            static_cast<float>(window.get_specification().height));

    world_transform_node.attach_child(&geometry_node);
    world_transform_node.get_translate_transform().translate_on_axis(
        10.0f, vq::graphics::transform::ITransform::s_world_front);
    scene.get_root_node()->attach_child(&world_transform_node);

    while (!window.should_close()) {
        window.update();
        renderer.render(scene, camera);
        world_transform_node.get_rotate_transform().rotate_euler_degrees(
            {0.0, 0.01, 0.0});
    }
    window.close();
}

/*----------------------------------------------------------------------------*/
