#include "rubik.hpp"

float  speed     = 180.0f;

enum class AppState { Idle, Executing, Scrambled, Solved, Done };

class Button
{
    Rectangle bounds;
    std::string label;
    Color colorNormal, colorHover, colorPressed, colorText, colorDisabled;
    bool hovered = false, pressed = false, disabled = false;

    public:
        Button(float x, float y, float w, float h, const std::string& lbl)
            : bounds{x + 2, y + 2, w - 2, h - 2}, label(lbl),
            colorNormal(BLUE100), colorHover(BLUE300),
            colorPressed(BLUE400), colorText(BACKGROUND), colorDisabled(BLUE900)
        { }

        bool update(bool disabled)
        {
            this->disabled = disabled;
            if (disabled) return false;
            Vector2 mouse = GetMousePosition();
            hovered  = CheckCollisionPointRec(mouse, bounds);
            pressed  = hovered && IsMouseButtonDown(MOUSE_LEFT_BUTTON);
            return     hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
        }

        void draw() const
        {
            Color current = disabled ? colorDisabled : (pressed ? colorPressed : (hovered ? colorHover : colorNormal));
            Color currentText = disabled ? GRAY : colorText;

            DrawRectangleRec(bounds, current);
            int fontSize  = 20;
            int textWidth = MeasureText(label.c_str(), fontSize);
            DrawText(label.c_str(),
                static_cast<int>(bounds.x + (bounds.width  - textWidth) / 2.0f),
                static_cast<int>(bounds.y + (bounds.height - fontSize)  / 2.0f),
                fontSize, currentText);
        }

        void setLabel(const std::string& l) { label = l; }
        const std::string &getLabel() { return label; }
};

class InputPanel
{
    public:

        Button Clear = Button(40.0f, 40.0f, 80.0f, 40.0f, "C");
        Button Speed = Button(120.0f, 40.0f, 80.0f, 40.0f, "x1");
        Button Erase = Button(200.0f, 40.0f, 80.0f, 40.0f, "<");
        Button Apply = Button(40.0f, 340.0f, 240.0f, 40.0f, "Apply");
        Button Solve = Button(40.0f, 380.0f, 240.0f, 40.0f, "Solve");
        Button Random = Button(40.0f, 420.0f, 240.0f, 40.0f, "Random");
        Button Reset = Button(40.0f, 460.0f, 240.0f, 40.0f, "Reset");

        Button U1 = Button(40.0f, 80.0f, 80.0f, 40.0f, "U");
        Button U3 = Button(120.0f, 80.0f, 80.0f, 40.0f, "U'");
        Button U2 = Button(200.0f, 80.0f, 80.0f, 40.0f, "U2");

        Button R1 = Button(40.0f, 120.0f, 80.0f, 40.0f, "R");
        Button R3 = Button(120.0f, 120.0f, 80.0f, 40.0f, "R'");
        Button R2 = Button(200.0f, 120.0f, 80.0f, 40.0f, "R2");

        Button F1 = Button(40.0f, 160.0f, 80.0f, 40.0f, "F");
        Button F3 = Button(120.0f, 160.0f, 80.0f, 40.0f, "F'");
        Button F2 = Button(200.0f, 160.0f, 80.0f, 40.0f, "F2");

        Button D1 = Button(40.0f, 200.0f, 80.0f, 40.0f, "D");
        Button D3 = Button(120.0f, 200.0f, 80.0f, 40.0f, "D'");
        Button D2 = Button(200.0f, 200.0f, 80.0f, 40.0f, "D2");

        Button L1 = Button(40.0f, 240.0f, 80.0f, 40.0f, "L");
        Button L3 = Button(120.0f, 240.0f, 80.0f, 40.0f, "L'");
        Button L2 = Button(200.0f, 240.0f, 80.0f, 40.0f, "L2");

        Button B1 = Button(40.0f, 280.0f, 80.0f, 40.0f, "B");
        Button B3 = Button(120.0f, 280.0f, 80.0f, 40.0f, "B'");
        Button B2 = Button(200.0f, 280.0f, 80.0f, 40.0f, "B2");

        void draw()
        {
            Clear.draw(); Speed.draw(); Erase.draw(); Reset.draw(); Apply.draw(); Solve.draw(); Random.draw();
            U1.draw(); U2.draw(); U3.draw();
            R1.draw(); R2.draw(); R3.draw();
            F1.draw(); F2.draw(); F3.draw();
            D1.draw(); D2.draw(); D3.draw();
            L1.draw(); L2.draw(); L3.draw();
            B1.draw(); B2.draw(); B3.draw();
        }
};

struct Vector3Int { int x, y, z; };

struct Sticker
{
    Vector3    localPos;
    Quaternion localRot;
    Vector3    size;
    Color      color;
};

struct Cubie
{
    Vector3Int         grid;
    Vector3            position;
    Quaternion         rotation;
    std::vector<Sticker> stickers;
};

struct RotationState
{
    bool   active    = false;
    Vector3 axis     = {0, 0, 0};
    int    axisIndex = 0;
    int    layer     = 0;
    int    direction = 1;
    float  angle     = 0.0f;
    float  target    = 90.0f;
};


class RubiksCube
{
    static constexpr float kStickerSize = 1.7f;
    static constexpr float kThickness   = 0.1f;
    static constexpr float kSpacing     = 2.0f;
    static constexpr float kSize        = 2.0f;

    std::vector<Cubie> cubies;
    RotationState      rot;

    public:
        RubiksCube() { init(); }

        bool isAnimating() const { return rot.active; }

        void startMove(Move m)
        {
            if (rot.active) return;
            rot = buildRotation(m);
        }

        void update(float dt)
        {
            if (!rot.active) return;

            float prev = rot.angle;
            rot.angle  = std::min(rot.angle + speed * dt, rot.target);
            float delta = rot.angle - prev;

            if (delta == 0.0f) return;

            Quaternion q = QuaternionFromAxisAngle(rot.axis, DEG2RAD * delta * rot.direction);
            for (auto& c : cubies)
                if (inRotatingLayer(c))
                    rotate(c, q);

            if (rot.angle >= rot.target)
            {
                snapGrid();
                rot.active = false;
            }
        }

        void draw()
        {
            for (auto& c : cubies)
                drawCubie(c);
        }

        void reset()
        {
            cubies.clear();
            rot = RotationState{};
            init();
        }

    private:
        void init()
        {
            Color faceColors[6] = { GREEN, BLUE, YELLOW, WHITE, RED, ORANGE };
            float off = kSize / 2.0f + 0.05f;

            for (int x = -1; x <= 1; ++x)
            for (int y = -1; y <= 1; ++y)
            for (int z = -1; z <= 1; ++z)
            {
                if (x == 0 && y == 0 && z == 0) continue;

                Cubie c;
                c.grid     = {x, y, z};
                c.position = {x * kSpacing, y * kSpacing, z * kSpacing};
                c.rotation = QuaternionIdentity();

                auto addSticker = [&](Vector3 pos, Vector3 sz, Color col)
                {
                    c.stickers.push_back({pos, QuaternionIdentity(), sz, col});
                };

                if (x ==  1) addSticker({ off,  0,   0  }, {kThickness,  kStickerSize, kStickerSize}, faceColors[0]);
                if (x == -1) addSticker({-off,  0,   0  }, {kThickness,  kStickerSize, kStickerSize}, faceColors[1]);
                if (y ==  1) addSticker({ 0,    off,  0  }, {kStickerSize, kThickness,  kStickerSize}, faceColors[2]);
                if (y == -1) addSticker({ 0,   -off,  0  }, {kStickerSize, kThickness,  kStickerSize}, faceColors[3]);
                if (z ==  1) addSticker({ 0,    0,   off }, {kStickerSize, kStickerSize, kThickness }, faceColors[4]);
                if (z == -1) addSticker({ 0,    0,  -off }, {kStickerSize, kStickerSize, kThickness }, faceColors[5]);

                cubies.push_back(c);
            }
        }

        bool inRotatingLayer(const Cubie& c) const
        {
            if (!rot.active) return false;
            if (rot.axisIndex == 0) return c.grid.x == rot.layer;
            if (rot.axisIndex == 1) return c.grid.y == rot.layer;
            return c.grid.z == rot.layer;
        }

        void rotate(Cubie& c, Quaternion q)
        {
            c.position = Vector3RotateByQuaternion(c.position, q);
            c.rotation = QuaternionMultiply(q, c.rotation);
        }

        void snapGrid()
        {
            for (auto& c : cubies)
            {
                if (!inRotatingLayer(c)) continue;
                c.grid.x = static_cast<int>(roundf(c.position.x / kSpacing));
                c.grid.y = static_cast<int>(roundf(c.position.y / kSpacing));
                c.grid.z = static_cast<int>(roundf(c.position.z / kSpacing));
            }
        }

        void drawCubie(Cubie& c)
        {
            Matrix model = MatrixMultiply(
                QuaternionToMatrix(c.rotation),
                MatrixTranslate(c.position.x, c.position.y, c.position.z)
            );

            rlPushMatrix();
            rlMultMatrixf(MatrixToFloat(model));
            DrawCube({0, 0, 0}, kSize, kSize, kSize, BLACK);

            for (auto& s : c.stickers)
            {
                Matrix st = MatrixMultiply(
                    QuaternionToMatrix(s.localRot),
                    MatrixTranslate(s.localPos.x, s.localPos.y, s.localPos.z)
                );
                rlPushMatrix();
                rlMultMatrixf(MatrixToFloat(st));
                DrawCube({0, 0, 0}, s.size.x, s.size.y, s.size.z, s.color);
                DrawCubeWires({0, 0, 0}, s.size.x, s.size.y, s.size.z, BLACK);
                rlPopMatrix();
            }

            rlPopMatrix();
        }

        RotationState buildRotation(Move m)
        {
            RotationState s;
            s.active = true;
            s.angle  = 0.0f;

            switch (m)
            {
                case R1:  s.axis={0,0,1}; s.axisIndex=2; s.layer= 1; s.direction=-1; s.target= 90; break; // ! correct
                case R2:  s.axis={0,0,1}; s.axisIndex=2; s.layer= 1; s.direction=-1; s.target=180; break; // ! correct
                case R3:  s.axis={0,0,1}; s.axisIndex=2; s.layer= 1; s.direction= 1; s.target= 90; break; // ! correct

                case L1:  s.axis={0,0,1}; s.axisIndex=2; s.layer=-1; s.direction= 1; s.target= 90; break; // ! correct
                case L2:  s.axis={0,0,1}; s.axisIndex=2; s.layer=-1; s.direction= 1; s.target=180; break; // ! correct
                case L3:  s.axis={0,0,1}; s.axisIndex=2; s.layer=-1; s.direction=-1; s.target= 90; break; // ! correct
                
                case U1:  s.axis={0,1,0}; s.axisIndex=1; s.layer= 1; s.direction=-1; s.target= 90; break; // ! correct
                case U2:  s.axis={0,1,0}; s.axisIndex=1; s.layer= 1; s.direction=-1; s.target=180; break; // ! correct
                case U3:  s.axis={0,1,0}; s.axisIndex=1; s.layer= 1; s.direction= 1; s.target= 90; break; // ! correct
                
                case D1:  s.axis={0,1,0}; s.axisIndex=1; s.layer=-1; s.direction= 1; s.target= 90; break; // ! correct
                case D2:  s.axis={0,1,0}; s.axisIndex=1; s.layer=-1; s.direction= 1; s.target=180; break; // ! correct
                case D3:  s.axis={0,1,0}; s.axisIndex=1; s.layer=-1; s.direction=-1; s.target= 90; break; // ! correct
                
                case F1:  s.axis={1,0,0}; s.axisIndex=0; s.layer=-1; s.direction= 1; s.target= 90; break;
                case F2:  s.axis={1,0,0}; s.axisIndex=0; s.layer=-1; s.direction= 1; s.target=180; break;
                case F3:  s.axis={1,0,0}; s.axisIndex=0; s.layer=-1; s.direction=-1; s.target= 90; break;
                
                case B1:  s.axis={1,0,0}; s.axisIndex=0; s.layer= 1; s.direction=-1; s.target= 90; break;
                case B2:  s.axis={1,0,0}; s.axisIndex=0; s.layer= 1; s.direction=-1; s.target=180; break;
                case B3:  s.axis={1,0,0}; s.axisIndex=0; s.layer= 1; s.direction= 1; s.target= 90; break;
                default:  s.active = false; break;
            }

            return s;
        }
};


class MoveExecutor
{
    std::queue<Move> moveQueue;
    bool             running = false;

    public:
        void enqueue(const std::vector<Move>& moves)
        {
            for (Move m : moves)
                moveQueue.push(m);
        }

        void update(RubiksCube& cube)
        {
            if (cube.isAnimating()) return;

            if (moveQueue.empty())
            {
                running = false;
                return;
            }

            cube.startMove(moveQueue.front());
            moveQueue.pop();
            running = true;
        }

        bool isEmpty()   const { return moveQueue.empty(); }
        bool isRunning() const { return running; }
};


class App
{
    AppState            state = AppState::Idle;
    MoveExecutor        executor;
    InputPanel          panel;
    RubiksCube          cube;

    int64_t             lastSolveMicros = 0;
    std::vector<Move>   scramblers;
    std::vector<Move>   solution;
    Camera3D            camera;

    public:
        App(const std::vector<Move> &scramblers) : scramblers(scramblers)
        {
            camera.position   = { 10.0f, 10.0f, 10.0f };
            camera.target     = { 0.0f, 0.0f, 0.0f };
            camera.up         = { 0.0f, 1.0f, 0.0f };
            camera.fovy       = 50.0f;
            camera.projection = CAMERA_PERSPECTIVE;
            Tables::instance();
        }

        void run()
        {
            InitWindow(1200, 800, "Rubik's");
            SetTargetFPS(60);

            while (!WindowShouldClose())
            {
                update(GetFrameTime());
                draw();
            }

            CloseWindow();
        }

    private:
        void update(float dt)
        {
            UpdateCamera(&camera, CAMERA_ORBITAL);
            cube.update(dt);
            executor.update(cube);
            tickStateMachine();
            updateInput();
        }

        void updateInput()
        {
            if (panel.Clear.update(state != AppState::Idle)) { scramblers.clear(); }
            if (panel.Erase.update(state != AppState::Idle)) { scramblers.pop_back(); }
            if (panel.Reset.update(state == AppState::Executing)) { cube.reset(); scramblers.clear(); solution.clear(); state = AppState::Idle; }
            if (panel.Random.update(state != AppState::Idle)) { scramblers.clear(); scramblers = scrambler(); }
            if (panel.Solve.update(state != AppState::Scrambled)) { solve(); }
            if (panel.Apply.update(state != AppState::Idle)) { apply(); }
            if (panel.Speed.update(false))
            {
                if (panel.Speed.getLabel() == "x1")
                {
                    speed = 360.0f;
                    panel.Speed.setLabel("x2");
                }
                else if (panel.Speed.getLabel() == "x2")
                {
                    speed = 540.0f;
                    panel.Speed.setLabel("x3");
                }
                else if (panel.Speed.getLabel() == "x3")
                {
                    speed = 60.0f;
                    panel.Speed.setLabel("x0.5");
                }
                else if (panel.Speed.getLabel() == "x0.5")
                {
                    speed = 180.0f;
                    panel.Speed.setLabel("x1");
                }
            }
        
            if (panel.U1.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(U1); }
            if (panel.U2.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(U2); }
            if (panel.U3.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(U3); }
            
            if (panel.R1.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(R1); }
            if (panel.R2.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(R2); }
            if (panel.R3.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(R3); }
            
            if (panel.F1.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(F1); }
            if (panel.F2.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(F2); }
            if (panel.F3.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(F3); }
            
            if (panel.D1.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(D1); }
            if (panel.D2.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(D2); }
            if (panel.D3.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(D3); }
            
            if (panel.L1.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(L1); }
            if (panel.L2.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(L2); }
            if (panel.L3.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(L3); }
            
            if (panel.B1.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(B1); }
            if (panel.B2.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(B2); }
            if (panel.B3.update(state != AppState::Idle)) { if (scramblers.size() >= 26) return; scramblers.push_back(B3); }
        }

        void tickStateMachine()
        {
            if (state == AppState::Executing && !executor.isRunning() && executor.isEmpty())
                state = AppState::Scrambled;

            if (state == AppState::Solved && !executor.isRunning() && executor.isEmpty())
                state = AppState::Done;
        }

        void apply()
        {
            if (scramblers.empty()) return;
            executor.enqueue(scramblers);
            state = AppState::Executing;
        }

        void solve()
        {
            auto t0 = std::chrono::high_resolution_clock::now();
            Solver solver(this->scramblers);
            this->solution = solver.solve();
            auto t1 = std::chrono::high_resolution_clock::now();
            lastSolveMicros = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
            executor.enqueue(solution);
            state = AppState::Solved;
        }

        void draw()
        {
            BeginDrawing();
            ClearBackground(BACKGROUND);

            BeginMode3D(camera);
            cube.draw();
            EndMode3D();

            panel.draw();
            drawHUD();

            EndDrawing();
        }

        void drawHUD()
        {
            std::string scramblersString ("scramblers: " + std::string(scramblers.empty() ? "None" : ""));
            for (Move m : scramblers)
                scramblersString += std::string(moveToString(m)) + " ";

            std::string solutionString ("solution: " + std::string(solution.empty() ? "None" : ""));
            for (Move m : solution)
                solutionString += std::string(moveToString(m)) + " ";

            DrawText(scramblersString.c_str(), 300, 40, 20, WHITE);
            DrawText(solutionString.c_str(), 300, 60, 20, WHITE);
            DrawText(("solve time: " + (solution.empty() ? "-" : std::to_string(lastSolveMicros)) + " microseconds").c_str(), 300, 80, 20, WHITE);
            DrawFPS(300, 100);
        }
};


int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cerr << "Wrong number of arguments" << std::endl;
        return 1;
    }
    try
    {
        App app(parser(av[1]));
        app.run();
    }
    catch (std::invalid_argument &e)
    {
        std::cerr << e.what() << std::endl;
    }
    catch (...)
    {
        std::cerr << "An error might have eccured during execution" << std::endl;
    }
}
