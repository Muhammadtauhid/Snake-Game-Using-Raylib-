#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>
#include <algorithm>

using namespace std;

// ── COLORS ───────────────────────────────────────────────────────────────────
Color green     = {166, 200, 100, 255}; // original background green
Color bgTop     = { 75,  0, 130, 255};  // deep purple  (gradient top)
Color bgBottom  = {  0, 80, 200, 255};  // deep blue    (gradient bottom)
Color borderA   = {  0, 180, 255, 255}; // neon cyan-blue  (border gradient A)
Color borderB   = {120,   0, 255, 255}; // neon violet     (border gradient B)
Color neonRed   = {255,  30,  30, 255}; // snake head
Color neonDkRed = {160,   0,   0, 255}; // snake body
Color neonGreen = { 57, 255,  20, 255}; // food tint
// ─────────────────────────────────────────────────────────────────────────────

int cellSize=20;
int cellCount=25;
int offset = 75;
double lastUpdatetime=0;

bool eventTrigger(double interval){
    double currentTime=GetTime();
    if(currentTime-lastUpdatetime>=interval){
        lastUpdatetime=currentTime;
        return true;
    }return false;
}


class Snake{
    public:
    deque<Vector2>body={Vector2{5,9},Vector2{4,9},Vector2{3,9}};
    Vector2 direction={1,0};
    bool addSegment=false;
    virtual void onCollision() = 0;//pure virtual function call
    void Draw(){
        for(size_t i=0;i<body.size();i++){
            float x=body[i].x;
            float y=body[i].y;
            Rectangle segment=Rectangle{offset+x*cellSize,offset+y*cellSize,(float)cellSize,(float)cellSize};
            Color segColor = (i == 0) ? neonRed : neonDkRed; // head vs body
            DrawRectangleRounded(segment,0.6,6,segColor);
        }
    }
    void Update(){
         //add body part
        if(addSegment==true){
            body.push_front(Vector2Add(body[0],direction));
            addSegment=false;
        }else{
            body.pop_back();    
            body.push_front(Vector2Add(body[0],direction)); 
        }
    }
    void Reset(){
    body = {Vector2{6,9},Vector2{5,9},Vector2{4,9}};
    direction={1,0};
    }
    void CheckBodyCollision(){
        for (size_t i = 1; i < body.size(); i++) {
            if (Vector2Equals(body[0], body[i])) {
                onCollision();
            }
    }
}
};

class Food{
    public:
    Texture2D texture;  //texture2d to hold pixeldata
        Vector2 position;//raylib vector holder holding x and y;
    //constructor
    Food(){
        Image image= LoadImage("Graphics/food.png");//to get image from file
        ImageResize(&image,cellSize,cellSize);//TO SIZE PNG
        texture = LoadTextureFromImage(image);//pass the image to texture
        UnloadImage(image);
        position=GenerateRandomPos({});
        
    }
    //destructor
    ~Food(){
        UnloadTexture(texture);
    }
    void Draw(){//to draw food
        DrawTexture(texture,offset+position.x*cellSize,offset+position.y*cellSize,BLUE);
    }
    //randomizer
    Vector2 GenerateRandomPos(deque<Vector2> snakeBody){
        float x = GetRandomValue(0, cellCount-1);
        float y= GetRandomValue(0, cellCount-1);
        return Vector2{x,y};
    }
};

class Game:public Snake{//single inheritence
    public:
    Food food=Food();
    bool running=true;
    int score=0;
    Sound eatsound;
    Sound wallsound;

    Game(){
        InitAudioDevice();
        eatsound = LoadSound("Sound/collect_1.wav");
        wallsound = LoadSound("Sound/computer_1.wav");
    };
    ~Game(){
        UnloadSound(eatsound);
        UnloadSound(wallsound);
        CloseAudioDevice();

    };
    void Draw(){
        food.Draw();
        Snake::Draw();
    }
    void onCollision() override { //overriding and using pure virtual
        GameOver(); 
    }
    void checkCollisionwithfood(){
        if(Vector2Equals(Snake::body[0],food.position)){
            food.position=food.GenerateRandomPos({});
            Snake::addSegment=true;
            score++;
            PlaySound(eatsound);
        }
    }
   void Update() {
    if (running) {
        Snake::Update();
        checkCollisionwithfood();
        Checkcoliwithedges(); 
        CheckBodyCollision();
    }
}
    void GameOver(){
        Snake::Reset();
        food.position=food.GenerateRandomPos(Snake::body);
        running =false;
        score=0;
        PlaySound(wallsound);
        
    }

    void Checkcoliwithedges(){
        if(Snake::body[0].x==cellCount || Snake::body[0].x==-1){
    GameOver();
        }else if(Snake::body[0].y==cellCount || Snake::body[0].y==-1){
    GameOver();
    }

}
};




int main () {
    cout<<"starting game";
    InitWindow(2*offset+cellSize*cellCount,2*offset+cellSize*cellCount,"Snake game.");
    SetTargetFPS(60);//runs while loop 60 times per sec
    Game game=Game();

    int W = 2*offset + cellSize*cellCount;
    int H = 2*offset + cellSize*cellCount;

    //drawloop
    while(WindowShouldClose()==false){
        BeginDrawing();
        if(eventTrigger(0.2)){  //slows down the events
            game.Update();
        }
        //inputs
        if(IsKeyPressed(KEY_UP)&&game.direction.y!=1){
            game.direction={0,-1};
            game.running=true;
        }
        if(IsKeyPressed(KEY_DOWN)&&game.direction.y!=-1){
            game.direction={0,1};
            game.running=true;
        }
        if(IsKeyPressed(KEY_LEFT)&&game.direction.x!=1){
            game.direction={-1,0};
            game.running=true;
        }
        if(IsKeyPressed(KEY_RIGHT)&&game.direction.x!=-1){
            game.direction={1,0};
            game.running=true;
        }

        ClearBackground(green);

        // ── Gradient border (4 sides) ────────────────────────────────────────
        int bx = offset-5,  by = offset-5;
        int bw = cellSize*cellCount+10,  bh = cellSize*cellCount+10;
        int bt = 5;
        DrawRectangleGradientH(bx,       by,       bw, bt, borderA, borderB); // top
        DrawRectangleGradientH(bx,       by+bh-bt, bw, bt, borderB, borderA); // bottom
        DrawRectangleGradientV(bx,       by,       bt, bh, borderA, borderB); // left
        DrawRectangleGradientV(bx+bw-bt, by,       bt, bh, borderB, borderA); // right

        DrawText("Project SpicySnake", offset-5, 20, 35, borderA);
        DrawText(TextFormat("%i",game.score),offset-5,offset+cellSize*cellCount+10,35,bgTop);
        game.Draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;

}