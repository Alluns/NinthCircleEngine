#include "NEngine.h"

#include "imgui-docking/imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "AssetManager.h"
#include "Objects/Camera.h"
#include "InputManager.h"
#include "Objects/Mesh.h"
#include "Objects/Controller.h"
#include "SceneParser.h"
#include "UI/EngineUI.h"


void NEngine::Start()
{
    if (!InitializeGLFW())   { Exit(); }
    if (!InitializeGLAD())   { Exit(); }
    if (!InitializeEngine()) { Exit(); }
    if (!InitializeImGui())  { Exit(); }
    
    Update();
}

void NEngine::Exit()
{
    m_is_running = false;
}

bool NEngine::InitializeGLFW()
{
    if (!glfwInit())
    {
        std::cout << "ERROR: Failed to initialize GLFW" << '\n';
        return false;
    }
    
    GLFWwindow* window = glfwCreateWindow(1920, 1080, "Ninth Circle Engine", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    
    return true;
}

bool NEngine::InitializeGLAD()
{
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "ERROR: Failed to initialize GLAD" << '\n';
        return false;
    }
    
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    // glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
    
    return true;
}

bool NEngine::InitializeImGui()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(glfwGetCurrentContext(), true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    return true;
}

bool NEngine::InitializeEngine()
{
    // Set the working directory path
    std::string path = std::filesystem::current_path().string();
    std::ranges::replace(path, '\\', '/');
    SetProjectPath(path);
    
    // TODO: Add a check to see if this is the first time the engine is started
    EngineUI::GetInstance()->LoadDefaultLayout();
    
    // TODO: Remove this when scene loading has been implemented
    Camera* camera = new Camera();
    camera->SetName("PlayerCamera");
    camera->SetParent(GetRoot());
    
    Controller* controller = new Controller(camera, camera);
    controller->SetName("Controller");
    
    AssetManager* asset_manager = AssetManager::GetInstance();
    
    asset_manager->LoadShader(GetProjectPath() + "/assets/shaders/simpleShader.vert.glsl", GetProjectPath() + "/assets/shaders/simpleShader.frag.glsl");
    
    Mesh* mesh = new Mesh({}, asset_manager->LoadStaticMeshes(GetProjectPath() + "/assets/static_meshes/soule.obj"), AssetManager::GetInstance()->GetAllShaders().at(GetProjectPath() + "/assets/shaders/simpleShader.vert.glsl" + " " + GetProjectPath() + "/assets/shaders/simpleShader.frag.glsl"));
    mesh->SetName("Soule");
    mesh->SetParent(GetRoot());
    
    for (auto& static_mesh : mesh->m_static_meshes)
    {
        // TODO: Make this the default texture for any static_mesh without one (nullptr)
        static_mesh->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/missing_texture.png"));
    }
    
    mesh->m_static_meshes[0]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/soule/Dress.png"));
    mesh->m_static_meshes[1]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/white.png"));
    mesh->m_static_meshes[2]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/soule/Eyes.png"));
    mesh->m_static_meshes[3]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/soule/Tail.png"));
    mesh->m_static_meshes[4]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/soule/Pumps.png"));
    mesh->m_static_meshes[5]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/soule/Horns.png"));
    mesh->m_static_meshes[6]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/soule/Hair.png"));
    mesh->m_static_meshes[7]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/soule/Body.png"));
    mesh->m_static_meshes[8]->SetTexture(asset_manager->LoadTexture(GetProjectPath() + "/assets/textures/black.png"));
    
    return true;
}

void NEngine::Update()
{
    while (m_is_running)
    {
        Logic();
        Render();
    }
}

void NEngine::Logic()
{
    InputManager::GetInstance()->Update();
    
    // Time
    const float current_frame = static_cast<float>(glfwGetTime());
    m_delta_time = current_frame - m_last_frame;
    m_last_frame = current_frame;
    m_engine_time_milliseconds += m_delta_time;
    
    // Update window size
    int window_width;
    int window_height;
    glfwGetWindowSize(glfwGetCurrentContext(), &window_width, &window_height);

    // Check if we should close the engine
    if (InputManager::GetInstance()->IsKeyJustPressed(GLFW_KEY_F10)) { Exit(); }
    if (glfwWindowShouldClose(glfwGetCurrentContext()))              { Exit(); }
    
    // TODO: Create a 'Viewport' class to handle this instead
    if (InputManager::GetInstance()->IsKeyJustPressed(GLFW_KEY_F))
        InputManager::GetInstance()->IsFocused(!InputManager::GetInstance()->IsFocused());
    
    if (InputManager::GetInstance()->IsKeyJustPressed(GLFW_KEY_1))
        SceneParser::GetInstance()->SaveScene(GetProjectPath() + "/save");
    
    if (InputManager::GetInstance()->IsKeyJustPressed(GLFW_KEY_2))
        SceneParser::GetInstance()->LoadScene(GetProjectPath() + "/save");
    
    // Update objects
    if (GetRoot())
        GetRoot()->Update(DeltaTime());
}

void NEngine::Render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0.1f, 0.17f, 0.34f, 1.0f);

    
    if (Object* root = GetRoot())
    {
        if (Camera* camera = root->GetFirstOfType<Camera>())
        {
            for (auto& [path, shader] : AssetManager::GetInstance()->GetAllShaders())
            {
                shader->SetMatrix4("projection", camera->GetProjection());
                shader->SetMatrix4("view", camera->GetView());
            }
            
            if (GetRoot())
                GetRoot()->Draw();
        }
    }
    
    EngineUI::GetInstance()->Render();
    
    glfwSwapBuffers(glfwGetCurrentContext());
}
