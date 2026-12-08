#include <chrono>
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
    WindowKeyHandler(vq::graphics::camera::ICamera& camera)
        : m_camera(camera), m_move_state(0) {}

    void handle(vq::io::KeyEvent& event) noexcept override {
        if (event.key == 'R' && event.action == 1) {
            vq::core::resource::ResourceManager::get_instance()
                .get_resource<vq::graphics::shader::Shader>("pbr_master_shader")
                .get()
                .reload();
        } else if (event.key == 'W') {
            if (event.action == 1) {
                m_move_state |=
                    1 << static_cast<uint8_t>(MoveDirection::MOVE_FORWARD);
            } else if (event.action == 0) {
                m_move_state &=
                    ~(1 << static_cast<uint8_t>(MoveDirection::MOVE_FORWARD));
            }
        } else if (event.key == 'A') {
            if (event.action == 1) {
                m_move_state |=
                    1 << static_cast<uint8_t>(MoveDirection::MOVE_LEFT);
            } else if (event.action == 0) {
                m_move_state &=
                    ~(1 << static_cast<uint8_t>(MoveDirection::MOVE_LEFT));
            }
        } else if (event.key == 'S') {
            if (event.action == 1) {
                m_move_state |=
                    1 << static_cast<uint8_t>(MoveDirection::MOVE_BACKWARD);
            } else if (event.action == 0) {
                m_move_state &=
                    ~(1 << static_cast<uint8_t>(MoveDirection::MOVE_BACKWARD));
            }
        } else if (event.key == 'D') {
            if (event.action == 1) {
                m_move_state |=
                    1 << static_cast<uint8_t>(MoveDirection::MOVE_RIGHT);
            } else if (event.action == 0) {
                m_move_state &=
                    ~(1 << static_cast<uint8_t>(MoveDirection::MOVE_RIGHT));
            }
        } else if (event.key == ' ') { // left CTRL
            if (event.action == 1) {
                m_move_state |= 1
                                << static_cast<uint8_t>(MoveDirection::MOVE_UP);
            } else if (event.action == 0) {
                m_move_state &=
                    ~(1 << static_cast<uint8_t>(MoveDirection::MOVE_UP));
            }
        } else if (event.key == 341) {
            if (event.action == 1) {
                m_move_state |=
                    1 << static_cast<uint8_t>(MoveDirection::MOVE_DOWN);
            } else if (event.action == 0) {
                m_move_state &=
                    ~(1 << static_cast<uint8_t>(MoveDirection::MOVE_DOWN));
            }
        }
    }

    void update(float delta_time) {
        if (m_move_state &
            (1 << static_cast<uint8_t>(MoveDirection::MOVE_FORWARD))) {
            m_camera.get_translate_transform().translate_on_axis(
                10.0f * delta_time,
                m_camera.get_view_transform().get_front_vector());
        }

        if (m_move_state &
            (1 << static_cast<uint8_t>(MoveDirection::MOVE_LEFT))) {
            m_camera.get_translate_transform().translate_on_axis(
                -10.0f * delta_time,
                m_camera.get_view_transform().get_right_vector());
        }

        if (m_move_state &
            (1 << static_cast<uint8_t>(MoveDirection::MOVE_BACKWARD))) {
            m_camera.get_translate_transform().translate_on_axis(
                -10.0f * delta_time,
                m_camera.get_view_transform().get_front_vector());
        }

        if (m_move_state &
            (1 << static_cast<uint8_t>(MoveDirection::MOVE_RIGHT))) {
            m_camera.get_translate_transform().translate_on_axis(
                10.0f * delta_time,
                m_camera.get_view_transform().get_right_vector());
        }

        if (m_move_state &
            (1 << static_cast<uint8_t>(MoveDirection::MOVE_UP))) {
            m_camera.get_translate_transform().translate_on_axis(
                5.0f * delta_time,
                vq::graphics::transform::ITransform::s_world_up);
        }

        if (m_move_state &
            (1 << static_cast<uint8_t>(MoveDirection::MOVE_DOWN))) {
            m_camera.get_translate_transform().translate_on_axis(
                -5.0f * delta_time,
                vq::graphics::transform::ITransform::s_world_up);
        }
    }

  private:
    enum class MoveDirection : uint8_t {
        MOVE_FORWARD  = 0,
        MOVE_LEFT     = 1,
        MOVE_BACKWARD = 2,
        MOVE_RIGHT    = 3,
        MOVE_UP       = 4,
        MOVE_DOWN     = 5
    };

    vq::graphics::camera::ICamera& m_camera;
    uint8_t m_move_state;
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

class WindowResizeHandler
    : public vq::core::event::EventHandler<vq::io::WindowResizeEvent> {
  public:
    WindowResizeHandler(vq::graphics::renderer::Renderer& renderer,
                        vq::graphics::camera::ICamera& camera)
        : m_renderer(renderer), m_camera(camera) {}

    void handle(vq::io::WindowResizeEvent& event) noexcept override {
        m_camera.get_projection_transform().set_viewport_aspect_ratio(
            static_cast<float>(event.width) / static_cast<float>(event.height));
        m_renderer.set_viewport_width(event.width);
        m_renderer.set_viewport_height(event.height);
    }

  private:
    vq::graphics::renderer::Renderer& m_renderer;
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
    resource_manager.load_resource<vq::graphics::texture::Texture2D>(
        "blue_noise_map", std::string(FAS_RESOURCE_PATH) + "textures/blue_noise.png");

    auto albedo_texture_handle =
        resource_manager.get_resource<vq::graphics::texture::Texture2D>(
            "brick_albedo");
    auto metallic_texture_handle =
        resource_manager.get_resource<vq::graphics::texture::Texture2D>(
            "brick_metallic");
    auto normal_texture_handle =
        resource_manager.get_resource<vq::graphics::texture::Texture2D>(
            "brick_normal");
    auto roughness_texture_handle =
        resource_manager.get_resource<vq::graphics::texture::Texture2D>(
            "brick_roughness");
    auto ambient_occlusion_texture_handle =
        resource_manager.get_resource<vq::graphics::texture::Texture2D>(
            "brick_ambient_occlusion");
    auto noise_texture_handle =
            resource_manager.get_resource<vq::graphics::texture::Texture2D>(
                "blue_noise_map");

    albedo_texture_handle.get().set_filter_min(
        vq::graphics::texture::TextureFilterType::NEAREST);
    albedo_texture_handle.get().set_filter_mag(
        vq::graphics::texture::TextureFilterType::NEAREST);
    metallic_texture_handle.get().set_filter_min(
        vq::graphics::texture::TextureFilterType::NEAREST);
    metallic_texture_handle.get().set_filter_mag(
        vq::graphics::texture::TextureFilterType::NEAREST);
    normal_texture_handle.get().set_filter_min(
        vq::graphics::texture::TextureFilterType::NEAREST);
    normal_texture_handle.get().set_filter_mag(
        vq::graphics::texture::TextureFilterType::NEAREST);
    roughness_texture_handle.get().set_filter_min(
        vq::graphics::texture::TextureFilterType::NEAREST);
    roughness_texture_handle.get().set_filter_mag(
        vq::graphics::texture::TextureFilterType::NEAREST);
    ambient_occlusion_texture_handle.get().set_filter_min(
        vq::graphics::texture::TextureFilterType::NEAREST);
    ambient_occlusion_texture_handle.get().set_filter_mag(
        vq::graphics::texture::TextureFilterType::NEAREST);
    noise_texture_handle.get().set_filter_min(
        vq::graphics::texture::TextureFilterType::NEAREST);
    noise_texture_handle.get().set_filter_mag(
        vq::graphics::texture::TextureFilterType::NEAREST);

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
    vq::graphics::camera::PerspectiveCamera camera(
        40.0f, 100.0f, 0.1f,
        static_cast<float>(window.get_specification().width) /
            static_cast<float>(window.get_specification().height));
    vq::graphics::renderer::Renderer renderer(
        window.get_specification().width, window.get_specification().height);

    WindowKeyHandler key_handler(camera);
    WindowMouseHandler mouse_handler(camera);
    WindowResizeHandler resize_handler(renderer, camera);
    window.attach_event_handler(key_handler);
    window.attach_event_handler(mouse_handler);
    window.attach_event_handler(resize_handler);

    auto& projection_transform = camera.get_projection_transform();
    reinterpret_cast<vq::graphics::transform::PerspectiveProjectionTransform&>(
        projection_transform)
        .set_viewport_aspect_ratio(
            static_cast<float>(window.get_specification().width) /
            static_cast<float>(window.get_specification().height));

    world_transform_node.attach_child(&geometry_node);
    world_transform_node.get_scale_transform().scale(glm::vec3(10.0f));
    world_transform_node.get_rotate_transform().rotate_on_axis_degrees(
        -90.0f, vq::graphics::transform::ITransform::s_world_right);
    world_transform_node.get_translate_transform().translate_on_axis(
        -2.0f, vq::graphics::transform::ITransform::s_world_up);
    scene.get_root_node()->attach_child(&world_transform_node);

    auto frame_start_time = std::chrono::high_resolution_clock::now();
    while (!window.should_close()) {
        auto now = std::chrono::high_resolution_clock::now();
        auto time_delta =
            std::chrono::duration<float>(now - frame_start_time).count();
        frame_start_time = now;

        window.update();
        key_handler.update(time_delta);
        renderer.render(scene, camera);
    }

    window.close();
}

/*----------------------------------------------------------------------------*/
