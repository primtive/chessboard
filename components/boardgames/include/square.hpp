#pragma once

#include <utility>
#include <cstdint>
#include <string_view>
#include <string>
#include <cassert>

constexpr char tolower(char c) { return (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c; }


class BoardColor {
   public:
    enum class underlying : std::int8_t { WHITE = 0, BLACK = 1, NONE = -1 };

    constexpr BoardColor() : color(underlying::NONE) {}
    constexpr BoardColor(underlying c) : color(c) { assert(isValid(static_cast<int>(c))); }
    constexpr BoardColor(int c) : BoardColor(static_cast<underlying>(c)) { assert(isValid(c)); }
    constexpr BoardColor(std::string_view str)
        : color(str == "w"   ? underlying::WHITE
                : str == "b" ? underlying::BLACK
                             : underlying::NONE) {}

    /**
     * @brief Gets the long string representation of the color
     * @return "White" for WHITE, "Black" for BLACK
     * "None" for NONE
     */
    [[nodiscard]] std::string longStr() const {
        switch (color) {
            case underlying::WHITE:
                return "White";
            case underlying::BLACK:
                return "Black";
            default:
                return "None";
        }
    }

    constexpr BoardColor operator~() const noexcept {
        assert(color != underlying::NONE);
        return BoardColor(static_cast<underlying>(static_cast<int>(color) ^ 1));
    }

    constexpr bool operator==(const BoardColor& rhs) const noexcept { return color == rhs.color; }
    constexpr bool operator!=(const BoardColor& rhs) const noexcept { return color != rhs.color; }

    constexpr operator int() const noexcept { return static_cast<int>(color); }

    explicit operator std::string() const {
        return color == underlying::WHITE ? "w" : color == underlying::BLACK ? "b" : "NONE";
    }

    [[nodiscard]] constexpr underlying internal() const noexcept { return color; }

    friend std::ostream& operator<<(std::ostream& os, const BoardColor& color) {
        return os << static_cast<std::string>(color);
    }

    static constexpr underlying WHITE = underlying::WHITE;
    static constexpr underlying BLACK = underlying::BLACK;
    static constexpr underlying NONE  = underlying::NONE;

   private:
    underlying color;

    static constexpr bool isValid(int c) { return c == 0 || c == 1 || c == -1; }
};

constexpr BoardColor::underlying operator~(BoardColor::underlying color) {
    return color == BoardColor::underlying::WHITE   ? BoardColor::underlying::BLACK
           : color == BoardColor::underlying::BLACK ? BoardColor::underlying::WHITE
                                               : BoardColor::underlying::NONE;
}


class File
{
public:
    enum class underlying : std::uint8_t
    {
        FILE_A,
        FILE_B,
        FILE_C,
        FILE_D,
        FILE_E,
        FILE_F,
        FILE_G,
        FILE_H,
        NO_FILE
    };

    constexpr File() : file(underlying::NO_FILE) {}
    constexpr File(underlying file) : file(file) {}
    constexpr File(int file) : file(static_cast<underlying>(file)) {}
    constexpr File(std::string_view sw)
        : file(static_cast<underlying>(static_cast<char>(tolower(static_cast<unsigned char>(sw[0]))) - 'a')) {}

    [[nodiscard]] constexpr underlying internal() const noexcept { return file; }

    constexpr bool operator==(const File &rhs) const noexcept { return file == rhs.file; }
    constexpr bool operator!=(const File &rhs) const noexcept { return file != rhs.file; }

    constexpr bool operator==(const underlying &rhs) const noexcept { return file == rhs; }
    constexpr bool operator!=(const underlying &rhs) const noexcept { return file != rhs; }

    constexpr bool operator>=(const File &rhs) const noexcept
    {
        return static_cast<int>(file) >= static_cast<int>(rhs.file);
    }
    constexpr bool operator<=(const File &rhs) const noexcept
    {
        return static_cast<int>(file) <= static_cast<int>(rhs.file);
    }

    constexpr bool operator>(const File &rhs) const noexcept
    {
        return static_cast<int>(file) > static_cast<int>(rhs.file);
    }

    constexpr bool operator<(const File &rhs) const noexcept
    {
        return static_cast<int>(file) < static_cast<int>(rhs.file);
    }

    constexpr File &operator+=(int rhs) noexcept
    {
        file = underlying(static_cast<int>(file) + rhs);
        return *this;
    }

    constexpr operator int() const noexcept { return static_cast<int>(file); }

    explicit operator std::string() const { return std::string(1, static_cast<char>(static_cast<int>(file) + 'a')); }

    static constexpr underlying FILE_A = underlying::FILE_A;
    static constexpr underlying FILE_B = underlying::FILE_B;
    static constexpr underlying FILE_C = underlying::FILE_C;
    static constexpr underlying FILE_D = underlying::FILE_D;
    static constexpr underlying FILE_E = underlying::FILE_E;
    static constexpr underlying FILE_F = underlying::FILE_F;
    static constexpr underlying FILE_G = underlying::FILE_G;
    static constexpr underlying FILE_H = underlying::FILE_H;
    static constexpr underlying NO_FILE = underlying::NO_FILE;

private:
    underlying file;
};

#define CHESS_DECLARE_RANK(N)                            \
    static constexpr auto SQ_A##N = underlying::SQ_A##N; \
    static constexpr auto SQ_B##N = underlying::SQ_B##N; \
    static constexpr auto SQ_C##N = underlying::SQ_C##N; \
    static constexpr auto SQ_D##N = underlying::SQ_D##N; \
    static constexpr auto SQ_E##N = underlying::SQ_E##N; \
    static constexpr auto SQ_F##N = underlying::SQ_F##N; \
    static constexpr auto SQ_G##N = underlying::SQ_G##N; \
    static constexpr auto SQ_H##N = underlying::SQ_H##N;


class Rank
{
public:
    enum class underlying
    {
        RANK_1,
        RANK_2,
        RANK_3,
        RANK_4,
        RANK_5,
        RANK_6,
        RANK_7,
        RANK_8,
        NO_RANK
    };

    constexpr Rank() : rank_(underlying::NO_RANK) {}
    constexpr Rank(underlying rank) : rank_(rank) {}
    constexpr Rank(int rank) : rank_(static_cast<underlying>(rank)) {}
    constexpr Rank(std::string_view sw)
        : rank_(static_cast<underlying>(static_cast<char>(tolower(static_cast<unsigned char>(sw[0]))) - '1')) {}

    [[nodiscard]] constexpr underlying internal() const noexcept { return rank_; }

    constexpr bool operator==(const Rank &rhs) const noexcept { return rank_ == rhs.rank_; }
    constexpr bool operator!=(const Rank &rhs) const noexcept { return rank_ != rhs.rank_; }

    constexpr bool operator==(const underlying &rhs) const noexcept { return rank_ == rhs; }
    constexpr bool operator!=(const underlying &rhs) const noexcept { return rank_ != rhs; }

    constexpr bool operator>=(const Rank &rhs) const noexcept
    {
        return static_cast<int>(rank_) >= static_cast<int>(rhs.rank_);
    }
    constexpr bool operator<=(const Rank &rhs) const noexcept
    {
        return static_cast<int>(rank_) <= static_cast<int>(rhs.rank_);
    }

    constexpr Rank &operator+=(int rhs) noexcept
    {
        rank_ = underlying(static_cast<int>(rank_) + rhs);
        return *this;
    }

    operator std::string() const { return std::string(1, static_cast<char>(static_cast<int>(rank_) + '1')); }

    constexpr operator int() const noexcept { return static_cast<int>(rank_); }

    [[nodiscard]] constexpr std::uint64_t bb() const noexcept { return 0xffULL << (8 * static_cast<int>(rank_)); }

    [[nodiscard]] static constexpr bool back_rank(Rank r, BoardColor color) noexcept
    {
        return r == Rank(static_cast<int>(color) * 7);
    }

    [[nodiscard]] static constexpr Rank rank(Rank r, BoardColor color) noexcept
    {
        return Rank((static_cast<int>(r) ^ (static_cast<int>(color) * 7)));
    }

    static constexpr underlying RANK_1 = underlying::RANK_1;
    static constexpr underlying RANK_2 = underlying::RANK_2;
    static constexpr underlying RANK_3 = underlying::RANK_3;
    static constexpr underlying RANK_4 = underlying::RANK_4;
    static constexpr underlying RANK_5 = underlying::RANK_5;
    static constexpr underlying RANK_6 = underlying::RANK_6;
    static constexpr underlying RANK_7 = underlying::RANK_7;
    static constexpr underlying RANK_8 = underlying::RANK_8;
    static constexpr underlying NO_RANK = underlying::NO_RANK;

private:
    underlying rank_;
};

class Square
{
public:
    // clang-format off
    enum class underlying {
        SQ_A1, SQ_B1, SQ_C1, SQ_D1, SQ_E1, SQ_F1, SQ_G1, SQ_H1,
        SQ_A2, SQ_B2, SQ_C2, SQ_D2, SQ_E2, SQ_F2, SQ_G2, SQ_H2,
        SQ_A3, SQ_B3, SQ_C3, SQ_D3, SQ_E3, SQ_F3, SQ_G3, SQ_H3,
        SQ_A4, SQ_B4, SQ_C4, SQ_D4, SQ_E4, SQ_F4, SQ_G4, SQ_H4,
        SQ_A5, SQ_B5, SQ_C5, SQ_D5, SQ_E5, SQ_F5, SQ_G5, SQ_H5,
        SQ_A6, SQ_B6, SQ_C6, SQ_D6, SQ_E6, SQ_F6, SQ_G6, SQ_H6,
        SQ_A7, SQ_B7, SQ_C7, SQ_D7, SQ_E7, SQ_F7, SQ_G7, SQ_H7,
        SQ_A8, SQ_B8, SQ_C8, SQ_D8, SQ_E8, SQ_F8, SQ_G8, SQ_H8,
        NO_SQ
    };
    // clang-format on

// when c++20
#if __cplusplus >= 202002L || (defined(_MSC_VER) && _MSVC_LANG >= 202002L)
    using enum underlying;
#else

    CHESS_DECLARE_RANK(1)
    CHESS_DECLARE_RANK(2)
    CHESS_DECLARE_RANK(3)
    CHESS_DECLARE_RANK(4)
    CHESS_DECLARE_RANK(5)
    CHESS_DECLARE_RANK(6)
    CHESS_DECLARE_RANK(7)
    CHESS_DECLARE_RANK(8)

    static constexpr auto NO_SQ = underlying::NO_SQ;

#endif

    constexpr Square() : sq_(underlying::NO_SQ) {}

    constexpr Square(int sq_) : sq_(static_cast<underlying>(sq_)) { assert(sq_ <= 64 && sq_ >= 0); }
    constexpr Square(File file, Rank rank) : sq_(static_cast<underlying>(file + rank * 8)) {}
    constexpr Square(Rank rank, File file) : sq_(static_cast<underlying>(file + rank * 8)) {}
    constexpr Square(underlying sq_) : sq_(sq_) {}
    constexpr Square(std::string_view str) : sq_(static_cast<underlying>((str[0] - 'a') + (str[1] - '1') * 8))
    {
        assert(str.size() >= 2);
    }

    constexpr Square operator^(const Square &s) const noexcept
    {
        return Square(static_cast<underlying>(static_cast<int>(sq_) ^ s.index()));
    };

    constexpr bool operator==(const Square &rhs) const noexcept { return sq_ == rhs.sq_; }

    constexpr bool operator!=(const Square &rhs) const noexcept { return sq_ != rhs.sq_; }

    constexpr bool operator>(const Square &rhs) const noexcept
    {
        return static_cast<int>(sq_) > static_cast<int>(rhs.sq_);
    }

    constexpr bool operator>=(const Square &rhs) const noexcept
    {
        return static_cast<int>(sq_) >= static_cast<int>(rhs.sq_);
    }

    constexpr bool operator<(const Square &rhs) const noexcept
    {
        return static_cast<int>(sq_) < static_cast<int>(rhs.sq_);
    }

    constexpr bool operator<=(const Square &rhs) const noexcept
    {
        return static_cast<int>(sq_) <= static_cast<int>(rhs.sq_);
    }

    constexpr Square operator+(const Square &rhs) const noexcept
    {
        return Square(static_cast<underlying>(static_cast<int>(sq_) + static_cast<int>(rhs.sq_)));
    }

    constexpr Square operator-(const Square &rhs) const noexcept
    {
        return Square(static_cast<underlying>(static_cast<int>(sq_) - static_cast<int>(rhs.sq_)));
    }

    constexpr Square &operator++() noexcept
    {
        sq_ = static_cast<underlying>(static_cast<int>(sq_) + 1);
        return *this;
    }

    constexpr Square operator++(int) noexcept
    {
        Square tmp(*this);
        operator++();
        return tmp;
    }

    constexpr Square &operator--() noexcept
    {
        sq_ = static_cast<underlying>(static_cast<int>(sq_) - 1);
        return *this;
    }

    constexpr Square operator--(int) noexcept
    {
        Square tmp(*this);
        operator--();
        return tmp;
    }

    /**
     * @brief Get a string representation of the square.
     */
    [[nodiscard]] operator std::string() const
    {
        std::string str;
        str += static_cast<std::string>(file());
        str += static_cast<std::string>(rank());
        return str;
    }

    [[nodiscard]] constexpr int index() const noexcept { return static_cast<int>(sq_); }

    [[nodiscard]] constexpr File file() const noexcept { return File(index() & 7); }
    [[nodiscard]] constexpr Rank rank() const noexcept { return Rank(index() >> 3); }

    /**
     * @brief Check if the square is light.
     * @return
     */
    [[nodiscard]] constexpr bool is_light() const noexcept
    {
        return (file() + rank()) & 1;
    }

    /**
     * @brief Check if the square is dark.
     * @return
     */
    [[nodiscard]] constexpr bool is_dark() const noexcept { return !is_light(); }

    /**
     * @brief Check if the square is vali.d
     * @return
     */
    [[nodiscard]] constexpr bool is_valid() const noexcept { return static_cast<std::int8_t>(sq_) < 64; }

    /**
     * @brief Check if the square is valid.
     * @param r
     * @param f
     * @return
     */
    [[nodiscard]] constexpr static bool is_valid(Rank r, File f) noexcept
    {
        return r >= Rank::RANK_1 && r <= Rank::RANK_8 && f >= File::FILE_A && f <= File::FILE_H;
    }

    /**
     * @brief Get the chebyshev distance between two squares.
     * @param sq_
     * @param sq2
     * @return
     */
    [[nodiscard]] static int distance(Square sq_, Square sq2) noexcept
    {
        return std::max(std::abs(sq_.file() - sq2.file()), std::abs(sq_.rank() - sq2.rank()));
    }

    /**
     * @brief Absolute value of sq_ - sq2.
     * @param sq_
     * @param sq2
     * @return
     */
    [[nodiscard]] static int value_distance(Square sq_, Square sq2) noexcept
    {
        return std::abs(sq_.index() - sq2.index());
    }

    /**
     * @brief Check if the squares share the same color. I.e. if they are both light or dark.
     * @param sq_
     * @param sq2
     * @return
     */
    [[nodiscard]] static constexpr bool same_color(Square sq_, Square sq2) noexcept
    {
        return ((9 * (sq_ ^ sq2).index()) & 8) == 0;
    }

    /**
     * @brief Check if the square is on the back rank.
     * @param sq_
     * @param color
     * @return
     */
    [[nodiscard]] static constexpr bool back_rank(Square sq_, BoardColor color) noexcept
    {
        return Rank::back_rank(sq_.rank(), color);
    }

    /**
     * @brief Flips the square vertically.
     * @return
     */
    constexpr Square &flip() noexcept
    {
        sq_ = static_cast<underlying>(static_cast<int>(sq_) ^ 56);
        return *this;
    }

    /**
     * @brief Flips the square vertically, depending on the color.
     * @param c
     * @return
     */
    [[nodiscard]] constexpr Square relative_square(BoardColor c) const noexcept
    {
        return Square(static_cast<int>(sq_) ^ (static_cast<int>(c) * 56));
    }

    [[nodiscard]] constexpr int diagonal_of() const noexcept { return 7 + rank() - file(); }

    [[nodiscard]] constexpr int antidiagonal_of() const noexcept { return rank() + file(); }

    /**
     * @brief Get the en passant square. Should only be called for valid ep positions.
     * @return
     */
    [[nodiscard]] constexpr Square ep_square() const noexcept
    {
        assert(rank() == Rank::RANK_3    // capture
               || rank() == Rank::RANK_4 // push
               || rank() == Rank::RANK_5 // push
               || rank() == Rank::RANK_6 // capture
        );
        return Square(static_cast<int>(sq_) ^ 8);
    }

    /**
     * @brief Get the destination square of the king after castling.
     * @param is_king_side
     * @param c
     * @return
     */
    [[nodiscard]] static constexpr Square castling_king_square(bool is_king_side, BoardColor c) noexcept
    {
        return Square(is_king_side ? Square::SQ_G1 : Square::SQ_C1).relative_square(c);
    }

    /**
     * @brief Get the destination square of the rook after castling.
     * @param is_king_side
     * @param c
     * @return
     */
    [[nodiscard]] static constexpr Square castling_rook_square(bool is_king_side, BoardColor c) noexcept
    {
        return Square(is_king_side ? Square::SQ_F1 : Square::SQ_D1).relative_square(c);
    }

    /**
     * @brief Maximum number of squares.
     * @return
     */
    [[nodiscard]] static constexpr int max() noexcept { return 64; }

    [[nodiscard]] static bool is_valid_string_sq(std::string_view str) noexcept
    {
        return str.size() == 2 && str[0] >= 'a' && str[0] <= 'h' && str[1] >= '1' && str[1] <= '8';
    }

    [[nodiscard]] static constexpr bool is_valid_sq(int sq_) noexcept { return sq_ >= 0 && sq_ < 64; }

private:
    underlying sq_;
};