#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <string>

struct Position {
    int x;  // vertical: a..h -> 1..8
    int y;  // horizontal: 1..8
};

bool parseCell(const std::string& text, Position& p) {
    if (text.size() != 2) {
        return false;
    }

    char file = static_cast<char>(std::tolower(static_cast<unsigned char>(text[0])));
    char rank = text[1];

    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') {
        return false;
    }

    p.x = file - 'a' + 1;
    p.y = rank - '0';
    return true;
}

bool sameCell(const Position& a, const Position& b) {
    return a.x == b.x && a.y == b.y;
}

bool isBetween(const Position& a, const Position& b, const Position& c) {
    // c is strictly between a and b only if all three cells lie on one line.
    // The check is separated for vertical, horizontal and diagonal lines,
    // because for a vertical line x is constant and only y changes.
    bool sameVertical = (a.x == b.x) && (b.x == c.x);
    bool sameHorizontal = (a.y == b.y) && (b.y == c.y);
    bool sameDiagonal = (std::abs(a.x - b.x) == std::abs(a.y - b.y)) &&
                        (std::abs(a.x - c.x) == std::abs(a.y - c.y)) &&
                        (std::abs(b.x - c.x) == std::abs(b.y - c.y));

    if (sameVertical) {
        return std::min(a.y, b.y) < c.y && c.y < std::max(a.y, b.y);
    }

    if (sameHorizontal) {
        return std::min(a.x, b.x) < c.x && c.x < std::max(a.x, b.x);
    }

    if (sameDiagonal) {
        return std::min(a.x, b.x) < c.x && c.x < std::max(a.x, b.x) &&
               std::min(a.y, b.y) < c.y && c.y < std::max(a.y, b.y);
    }

    return false;
}

bool rookAttacksKing(const Position& king, const Position& rook, const Position& bishop) {
    bool sameLine = (king.x == rook.x) || (king.y == rook.y);
    bool blockedByBishop = isBetween(king, rook, bishop);
    return sameLine && !blockedByBishop;
}

bool bishopAttacksKing(const Position& king, const Position& bishop, const Position& rook) {
    bool sameDiagonal = std::abs(king.x - bishop.x) == std::abs(king.y - bishop.y);
    bool blockedByRook = isBetween(king, bishop, rook);
    return sameDiagonal && !blockedByRook;
}

int main() {
    std::string kingText, rookText, bishopText;
    Position king{}, rook{}, bishop{};

    std::cout << "Введите координату белого короля (например e1): ";
    std::cin >> kingText;
    std::cout << "Введите координату черной ладьи (например e8): ";
    std::cin >> rookText;
    std::cout << "Введите координату черного слона (например h4): ";
    std::cin >> bishopText;

    if (!parseCell(kingText, king) || !parseCell(rookText, rook) || !parseCell(bishopText, bishop)) {
        std::cout << "Ошибка: координаты должны быть в формате a1..h8.\n";
        return 1;
    }

    if (sameCell(king, rook) || sameCell(king, bishop) || sameCell(rook, bishop)) {
        std::cout << "Ошибка: две фигуры не могут находиться на одной клетке.\n";
        return 1;
    }

    bool rookThreat = rookAttacksKing(king, rook, bishop);
    bool bishopThreat = bishopAttacksKing(king, bishop, rook);

    if (rookThreat && bishopThreat) {
        std::cout << "Результат: королю угрожают черная ладья и черный слон.\n";
    } else if (rookThreat) {
        std::cout << "Результат: королю угрожает черная ладья.\n";
    } else if (bishopThreat) {
        std::cout << "Результат: королю угрожает черный слон.\n";
    } else {
        std::cout << "Результат: угрозы королю нет.\n";
    }

    return 0;
}
