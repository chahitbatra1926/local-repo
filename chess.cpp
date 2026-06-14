#include <iostream>
#include <cmath> // abs() function ke liye zaroori

using namespace std;

// ==========================================
// 1. ABSTRACT BASE CLASS: Piece
// ==========================================
class Piece {
protected:
    bool isWhite;
    int x;
    int y;

public:
    Piece(bool white, int startX, int startY) {
        isWhite = white;
        x = startX;
        y = startY;
    }

    virtual ~Piece() {} // Virtual Destructor

    bool checkIsWhite() { 
        return isWhite; 
    }

    void setPosition(int newX, int newY) { 
        x = newX; 
        y = newY; 
    }

    // Pure Virtual Functions (Rules for children)
    virtual char getSymbol() = 0;
    virtual bool isValidMove(int startX, int startY, int endX, int endY) = 0;
};

// ==========================================
// 2. ROOK (Haathi) - Straight Move
// ==========================================
class Rook : public Piece {
public:
    Rook(bool white, int startX, int startY) : Piece(white, startX, startY) {}

    char getSymbol() { 
        if (isWhite) return 'R'; else return 'r'; 
    }

    bool isValidMove(int startX, int startY, int endX, int endY)  { 
        if (startX == endX && startY == endY) return false;

        // Ya to Row same, ya Column same
        if (startX == endX || startY == endY) {
            return true;
        }
        return false; 
    }
};

// ==========================================
// 3. BISHOP (Oont) - Diagonal Move
// ==========================================
class Bishop : public Piece {
public:
    Bishop(bool white, int startX, int startY) : Piece(white, startX, startY) {}

    char getSymbol()  { 
        if (isWhite) return 'B'; else return 'b'; 
    }

    bool isValidMove(int startX, int startY, int endX, int endY) override { 
        if (startX == endX && startY == endY) return false;

        int rowDiff = abs(startX - endX);
        int colDiff = abs(startY - endY);

        // Row aur Column ka difference barabar hona chahiye
        if (rowDiff == colDiff) {
            return true;
        }
        return false; 
    }
};

// ==========================================
// 4. QUEEN (Wazir) - Rook + Bishop
// ==========================================
class Queen : public Piece {
public:
    Queen(bool white, int startX, int startY) : Piece(white, startX, startY) {}

    char getSymbol()  { 
        if (isWhite) return 'Q'; else return 'q'; 
    }

    bool isValidMove(int startX, int startY, int endX, int endY)  { 
        if (startX == endX && startY == endY) return false;

        int rowDiff = abs(startX - endX);
        int colDiff = abs(startY - endY);

        bool straightMove = (startX == endX || startY == endY);
        bool diagonalMove = (rowDiff == colDiff);

        if (straightMove || diagonalMove) {
            return true;
        }
        return false; 
    }
};

// ==========================================
// 5. KNIGHT (Ghoda) - 'L' Shape Move
// ==========================================
class Knight : public Piece {
public:
    Knight(bool white, int startX, int startY) : Piece(white, startX, startY) {}

    char getSymbol() override { 
        if (isWhite) return 'N'; else return 'n'; 
    }

    bool isValidMove(int startX, int startY, int endX, int endY) override { 
        int rowDiff = abs(startX - endX);
        int colDiff = abs(startY - endY);

        // 2.5 kadam (2 + 1 ya 1 + 2)
        if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2)) {
            return true;
        }
        return false; 
    }
};

// ==========================================
// 6. KING (Raja) - 1 Step Any Direction
// ==========================================
class King : public Piece {
public:
    King(bool white, int startX, int startY) : Piece(white, startX, startY) {}

    char getSymbol() override { 
        if (isWhite) return 'K'; else return 'k'; 
    }

    bool isValidMove(int startX, int startY, int endX, int endY) override { 
        if (startX == endX && startY == endY) return false;

        int rowDiff = abs(startX - endX);
        int colDiff = abs(startY - endY);

        // Max 1 kadam ki doori
        if (rowDiff <= 1 && colDiff <= 1) {
            return true;
        }
        return false; 
    }
};

// ==========================================
// 7. PAWN (Pyada) - Straight Move & Diagonal Capture
// ==========================================
class Pawn : public Piece {
public:
    Pawn(bool white, int startX, int startY) : Piece(white, startX, startY) {}

    char getSymbol() override { 
        if (isWhite) return 'P'; else return 'p'; 
    }

    bool isValidMove(int startX, int startY, int endX, int endY) override { 
        if (startX == endX && startY == endY) return false;

        int direction;
        if (isWhite) direction = -1;  // White upar (kam x) jayega
        else direction = 1;           // Black neeche (zyada x) aayega

        // 1. Normal Move: 1 kadam seedha
        if (endX == startX + direction && endY == startY) {
            return true;
        }

        // 2. Capture Move: 1 kadam aage, aur 1 kadam tedha (left/right)
        int colDiff = abs(startY - endY);
        if (endX == startX + direction && colDiff == 1) {
            return true;
        }

        return false;
    }
};


// (Ye maan kar chal rahe hain ki Piece aur uski saari derived classes iske upar likhi hui hain)

class Board {
private:
    // 8x8 ka khufiya (private) maidan
    Piece* grid[8][8]; 

public:
    // ==========================================
    // 1. CONSTRUCTOR (Game Start hote hi)
    // ==========================================
    Board() {
        // Shuru me board saaf karo
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                grid[i][j] = nullptr;
            }
        }
        // Pieces ko unki jagah par lagao
        setupBoard();
    }

    // ==========================================
    // 2. SETUP BOARD (Fauj Taiyaar Karna)
    // ==========================================
    void setupBoard() {
        // --- BLACK PIECES (isWhite = false) ---
        grid[0][0] = new Rook(false, 0, 0);
        grid[0][1] = new Knight(false, 0, 1);
        grid[0][2] = new Bishop(false, 0, 2);
        grid[0][3] = new Queen(false, 0, 3);
        grid[0][4] = new King(false, 0, 4);
        grid[0][5] = new Bishop(false, 0, 5);
        grid[0][6] = new Knight(false, 0, 6);
        grid[0][7] = new Rook(false, 0, 7);
        for (int j = 0; j < 8; j++) grid[1][j] = new Pawn(false, 1, j);

        // --- WHITE PIECES (isWhite = true) ---
        for (int j = 0; j < 8; j++) grid[6][j] = new Pawn(true, 6, j);
        grid[7][0] = new Rook(true, 7, 0);
        grid[7][1] = new Knight(true, 7, 1);
        grid[7][2] = new Bishop(true, 7, 2);
        grid[7][3] = new Queen(true, 7, 3);
        grid[7][4] = new King(true, 7, 4);
        grid[7][5] = new Bishop(true, 7, 5);
        grid[7][6] = new Knight(true, 7, 6);
        grid[7][7] = new Rook(true, 7, 7);
    }

    // ==========================================
    // 3. DISPLAY BOARD (Screen par dikhana)
    // ==========================================
    void displayBoard() {
        cout << "\n   0 1 2 3 4 5 6 7\n";
        cout << "  \n";
        for (int i = 0; i < 8; i++) {
            cout << i << "  ";
            for (int j = 0; j < 8; j++) {
                if (grid[i][j] == nullptr) {
                    cout << ". ";
                } else {
                    cout << grid[i][j]->getSymbol() << " ";
                }
            }
            cout << "" << endl;
        }
        cout << "  \n";
    }

    // ==========================================
    // 4. GET PIECE (Umpire ke liye khidki)
    // ==========================================
    // GameControl class ise use karegi dekhne ke liye ki raste me kaun hai
    Piece* getPiece(int x, int y) {
        // Agar coordinates board ke bahar hain
        if (x < 0 || x > 7 || y < 0 || y > 7) {
            return nullptr; 
        }
        return grid[x][y];
    }

    // ==========================================
    // 5. MOVE PIECE (Blind Mover)
    // ==========================================
    // Ye function sirf piece ko uthakar rakhta hai, Rules Check nahi karta!
    // Rules check karna 'GameControl' class ki zimmedari hai.
    void movePiece(int startX, int startY, int endX, int endY) {
        // Agar destination par koi dushman hai, to use memory se uda do (Capture)
        if (grid[endX][endY] != nullptr) {
            delete grid[endX][endY];
        }

        // Piece ko nayi jagah daalo
        grid[endX][endY] = grid[startX][startY];
        
        // Purani jagah khali karo
        grid[startX][startY] = nullptr;
        
        // Piece ko batao ki uski nayi coordinates kya hain
        grid[endX][endY]->setPosition(endX, endY);
    }

    // ==========================================
    // 6. DESTRUCTOR (Memory Safai)
    // ==========================================
    ~Board() {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (grid[i][j] != nullptr) {
                    delete grid[i][j];
                    grid[i][j] = nullptr;
                }
            }
        }
    }
};

class GameControl{
    bool isWhiteTurn;
    bool over;
    Board gameboard;
public:
    GameControl() {
        isWhiteTurn = true; 
        over = false;
    }
    void changeTurn() {
        isWhiteTurn = !isWhiteTurn;
    }

    bool pawnMove(Piece* currp,Piece* capp, int startY, int endY){
        
        char m = currp->getSymbol();
        if (m == 'P' || m == 'p') {
            
            
            if (startY == endY) {
                
                if (capp != nullptr) {
                    cout << "Invalid" << endl;
                    return false; 
                }
            }
            
            else {
                
                if (capp == nullptr) {
                    cout << "Invalid" << endl;
                    return false;
                }
            }
        }
        return true;


        }
    void executeMove(int sx, int sy, int ex, int ey) {
        Piece* currPiece = gameboard.getPiece(sx, sy);
        Piece* capturePiece = gameboard.getPiece(ex, ey);

        
        if (currPiece->checkIsWhite() != isWhiteTurn) {
            cout << "Not your turn!" << endl;
            return;
        }

        
        if (capturePiece != nullptr) {
            if (capturePiece->checkIsWhite() == currPiece->checkIsWhite()) {
                cout << "CAN'T CAPTURE SAME COLOR PIECE!" << endl;
                return;
            }
        }

        
        if (currPiece->isValidMove(sx, sy, ex, ey) == false) {
            cout << "Invalid Move Geometry!" << endl;
            return;
        }

        
        if (pawnMove(currPiece, capturePiece, sy, ey) == false) {
            return; 
        }
        if (capturePiece != nullptr) {
            char capSym = capturePiece->getSymbol();
            if (capSym == 'K') {
                cout << "\n BLACK WINS! White King is captured! " << endl;
                over = true; 
            } 
            else if (capSym == 'k') {
                cout << "\n WHITE WINS! Black King is captured! " << endl;
                over = true; 
            }
        }

        

        
        gameboard.movePiece(sx, sy, ex, ey);
        changeTurn(); 
    }

    void gamestart(){
        cout<<"---GAME START---"<<endl;
        while (over == false)
        {
            gameboard.displayBoard();
            if (isWhiteTurn)
            {
                cout<<"White's turn!"<<endl;
            }
            else{
                cout<<"Black's turn!"<<endl;
            }

            int sx, sy, ex, ey;
            cout<<"enter move: ";
            cin>> sx>>sy>>ex>>ey;
            executeMove(sx, sy, ex, ey);
            
        }
        cout<<"Game over!"<<endl;
        
    }
    
        
    };

int main(){
    GameControl g;
    g.gamestart();

    return 0;
}