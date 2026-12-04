#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>
#include <vector>

using namespace sf;
using namespace std;

// ============================================================
// CAU HINH CHUONG TRINH
// ============================================================

const int MAX_SIZE = 5;

const float WINDOW_WIDTH = 1000.0f;
const float WINDOW_HEIGHT = 900.0f;

const float BOARD_SIZE = 600.0f;

const float BOARD_X = 200.0f;
const float BOARD_Y = 170.0f;

// ============================================================
// CHE DO CHOI
// ============================================================

enum GameMode
{
    MENU,
    PVP_3X3,
    PVC_3X3,
    PVP_5X5,
    PVC_5X5
};

// ============================================================
// LICH SU DIEM
// ============================================================

const string FILE_DIEM = "diem.txt";

const int SO_KET_QUA_HIEN = 5;

struct KetQua
{
    int cheDo;
    int diemX;
    int diemO;
    int diemHoa;
    long long thoiGian;
};

// ------------------------------------------------------------
// LUU 1 PHIEN CHOI VAO CUOI FILE
// Moi dong: cheDo diemX diemO diemHoa thoiGian
// ------------------------------------------------------------

void luuKetQua(
    GameMode cheDo,
    int diemX,
    int diemO,
    int diemHoa)
{
    if (cheDo == MENU)
        return;

    // Chua choi van nao -> khong luu
    if (diemX + diemO + diemHoa == 0)
        return;

    ofstream file(
        FILE_DIEM,
        ios::app);

    if (!file)
    {
        cout << "Khong mo duoc file " << FILE_DIEM << "\n";
        return;
    }

    file << static_cast<int>(cheDo) << ' '
         << diemX << ' '
         << diemO << ' '
         << diemHoa << ' '
         << static_cast<long long>(time(nullptr))
         << '\n';
}

// ------------------------------------------------------------
// DOC CAC PHIEN GAN NHAT (MOI NHAT DUNG DAU)
// ------------------------------------------------------------

vector<KetQua> docKetQuaGanNhat(int soLuong)
{
    vector<KetQua> tatCa;

    ifstream file(FILE_DIEM);

    KetQua kq;

    while (file >> kq.cheDo >> kq.diemX >> kq.diemO >> kq.diemHoa >> kq.thoiGian)
    {
        if (kq.cheDo >= PVP_3X3 &&
            kq.cheDo <= PVC_5X5)
        {
            tatCa.push_back(kq);
        }
    }

    vector<KetQua> ganNhat;

    for (int i = static_cast<int>(tatCa.size()) - 1;
         i >= 0 && static_cast<int>(ganNhat.size()) < soLuong;
         i--)
    {
        ganNhat.push_back(tatCa[i]);
    }

    return ganNhat;
}

// ------------------------------------------------------------
// DINH DANG THOI GIAN: dd/mm hh:mm
// ------------------------------------------------------------

string dinhDangThoiGian(long long thoiGian)
{
    time_t t =
        static_cast<time_t>(thoiGian);

    tm *tg = localtime(&t);

    if (tg == nullptr)
        return "";

    char buf[32];

    strftime(buf, sizeof(buf), "%d/%m %H:%M", tg);

    return buf;
}

// ============================================================
// KHOI TAO BAN CO
// ============================================================

void khoiTaoBan(char ban[][MAX_SIZE], int kichThuoc)
{
    for (int i = 0; i < kichThuoc; i++)
    {
        for (int j = 0; j < kichThuoc; j++)
        {
            ban[i][j] = ' ';
        }
    }
}

// ============================================================
// KIEM TRA O HOP LE
// ============================================================

bool oHopLe(int hang, int cot, int kichThuoc)
{
    return hang >= 0 &&
           hang < kichThuoc &&
           cot >= 0 &&
           cot < kichThuoc;
}

// ============================================================
// KIEM TRA O TRONG
// ============================================================

bool oTrong(
    char ban[][MAX_SIZE],
    int hang,
    int cot,
    int kichThuoc)
{
    if (!oHopLe(hang, cot, kichThuoc))
        return false;

    return ban[hang][cot] == ' ';
}

// ============================================================
// KIEM TRA THANG
//
// 3x3 -> 3 o lien tiep
// 5x5 -> 4 o lien tiep
// ============================================================

bool kiemTraThang(
    char ban[][MAX_SIZE],
    int kichThuoc,
    char kyHieu)
{
    int canThang;

    if (kichThuoc == 3)
        canThang = 3;
    else
        canThang = 4;

    // --------------------------------------------------------
    // KIEM TRA HANG NGANG
    // --------------------------------------------------------

    for (int i = 0; i < kichThuoc; i++)
    {
        for (int j = 0;
             j <= kichThuoc - canThang;
             j++)
        {
            bool thang = true;

            for (int k = 0; k < canThang; k++)
            {
                if (ban[i][j + k] != kyHieu)
                {
                    thang = false;
                    break;
                }
            }

            if (thang)
                return true;
        }
    }

    // --------------------------------------------------------
    // KIEM TRA COT DOC
    // --------------------------------------------------------

    for (int j = 0; j < kichThuoc; j++)
    {
        for (int i = 0;
             i <= kichThuoc - canThang;
             i++)
        {
            bool thang = true;

            for (int k = 0; k < canThang; k++)
            {
                if (ban[i + k][j] != kyHieu)
                {
                    thang = false;
                    break;
                }
            }

            if (thang)
                return true;
        }
    }

    // --------------------------------------------------------
    // DUONG CHEO XUONG PHAI
    // --------------------------------------------------------

    for (int i = 0; i < kichThuoc; i++)
    {
        for (int j = 0; j < kichThuoc; j++)
        {
            if (i + canThang <= kichThuoc &&
                j + canThang <= kichThuoc)
            {
                bool thang = true;

                for (int k = 0; k < canThang; k++)
                {
                    if (ban[i + k][j + k] != kyHieu)
                    {
                        thang = false;
                        break;
                    }
                }

                if (thang)
                    return true;
            }
        }
    }

    // --------------------------------------------------------
    // DUONG CHEO XUONG TRAI
    // --------------------------------------------------------

    for (int i = 0; i < kichThuoc; i++)
    {
        for (int j = 0; j < kichThuoc; j++)
        {
            if (i + canThang <= kichThuoc &&
                j - canThang + 1 >= 0)
            {
                bool thang = true;

                for (int k = 0; k < canThang; k++)
                {
                    if (ban[i + k][j - k] != kyHieu)
                    {
                        thang = false;
                        break;
                    }
                }

                if (thang)
                    return true;
            }
        }
    }

    return false;
}

// ============================================================
// KIEM TRA HOA
// ============================================================

bool kiemTraHoa(
    char ban[][MAX_SIZE],
    int kichThuoc)
{
    for (int i = 0; i < kichThuoc; i++)
    {
        for (int j = 0; j < kichThuoc; j++)
        {
            if (ban[i][j] == ' ')
                return false;
        }
    }

    return true;
}

// ============================================================
// KIEM TRA MAY CO THE THANG TAI O NAY KHONG
// ============================================================

bool coTheThang(
    char ban[][MAX_SIZE],
    int kichThuoc,
    int hang,
    int cot,
    char kyHieu)
{
    if (!oTrong(ban, hang, cot, kichThuoc))
        return false;

    ban[hang][cot] = kyHieu;

    bool ketQua =
        kiemTraThang(ban, kichThuoc, kyHieu);

    ban[hang][cot] = ' ';

    return ketQua;
}

// ============================================================
// MAY DI
//
// 1. Neu may thang duoc -> danh
// 2. Neu X sap thang -> chan
// 3. Khong co -> random
// ============================================================

void mayDi(
    char ban[][MAX_SIZE],
    int kichThuoc)
{
    // --------------------------------------------------------
    // 1. TIM NUOC THANG CHO MAY
    // --------------------------------------------------------

    for (int i = 0; i < kichThuoc; i++)
    {
        for (int j = 0; j < kichThuoc; j++)
        {
            if (coTheThang(
                    ban,
                    kichThuoc,
                    i,
                    j,
                    'O'))
            {
                ban[i][j] = 'O';
                return;
            }
        }
    }

    // --------------------------------------------------------
    // 2. CHAN X
    // --------------------------------------------------------

    for (int i = 0; i < kichThuoc; i++)
    {
        for (int j = 0; j < kichThuoc; j++)
        {
            if (coTheThang(
                    ban,
                    kichThuoc,
                    i,
                    j,
                    'X'))
            {
                ban[i][j] = 'O';
                return;
            }
        }
    }

    // --------------------------------------------------------
    // 3. CHON NGU NHIEN
    // --------------------------------------------------------

    int hang;
    int cot;

    do
    {
        hang = rand() % kichThuoc;
        cot = rand() % kichThuoc;

    } while (!oTrong(
        ban,
        hang,
        cot,
        kichThuoc));

    ban[hang][cot] = 'O';
}

// ============================================================
// VE CHU
// ============================================================

void veChu(
    RenderWindow &cuaSo,
    Font &font,
    const string &text,
    float x,
    float y,
    unsigned int size,
    Color mau)
{
    Text chu(font);

    chu.setString(text);
    chu.setCharacterSize(size);
    chu.setFillColor(mau);

    FloatRect bounds =
        chu.getLocalBounds();

    chu.setOrigin(
        Vector2f(
            bounds.position.x +
                bounds.size.x / 2.0f,

            bounds.position.y +
                bounds.size.y / 2.0f));

    chu.setPosition(
        Vector2f(x, y));

    cuaSo.draw(chu);
}

// ============================================================
// VE NUT
// ============================================================

bool veNut(
    RenderWindow &cuaSo,
    Font &font,
    const string &text,
    float x,
    float y,
    float width,
    float height,
    Vector2i viTriChuot)
{
    RectangleShape nut(
        Vector2f(
            width,
            height));

    nut.setPosition(
        Vector2f(x, y));

    bool hover =
        viTriChuot.x >= x &&
        viTriChuot.x <= x + width &&
        viTriChuot.y >= y &&
        viTriChuot.y <= y + height;

    if (hover)
    {
        nut.setFillColor(
            Color(70, 130, 200));
    }
    else
    {
        nut.setFillColor(
            Color(45, 90, 150));
    }

    nut.setOutlineThickness(2);

    nut.setOutlineColor(
        Color(220, 220, 220));

    cuaSo.draw(nut);

    veChu(
        cuaSo,
        font,
        text,
        x + width / 2.0f,
        y + height / 2.0f,
        21,
        Color::White);

    return hover;
}

// ============================================================
// VE MENU
// ============================================================

string tenCheDo(GameMode cheDo);

void veLichSu(
    RenderWindow &cuaSo,
    Font &font,
    const vector<KetQua> &lichSu);

void veMenu(
    RenderWindow &cuaSo,
    Font &font,
    Vector2i viTriChuot,
    const vector<KetQua> &lichSu)
{
    cuaSo.clear(
        Color(24, 29, 44));

    // --------------------------------------------------------
    // TIEU DE
    // --------------------------------------------------------

    veChu(
        cuaSo,
        font,
        "TIC TAC TOE",
        WINDOW_WIDTH / 2.0f,
        70,
        52,
        Color(255, 210, 50));

    veChu(
        cuaSo,
        font,
        "CHON CHE DO CHOI",
        WINDOW_WIDTH / 2.0f,
        125,
        23,
        Color(220, 220, 220));

    // --------------------------------------------------------
    // CAC NUT CHE DO
    // --------------------------------------------------------

    veNut(
        cuaSo,
        font,
        "2 NGUOI - 3x3",
        300,
        190,
        400,
        65,
        viTriChuot);

    veNut(
        cuaSo,
        font,
        "CHOI MAY - 3x3",
        300,
        275,
        400,
        65,
        viTriChuot);

    veNut(
        cuaSo,
        font,
        "2 NGUOI - 5x5",
        300,
        360,
        400,
        65,
        viTriChuot);

    veNut(
        cuaSo,
        font,
        "CHOI MAY - 5x5",
        300,
        445,
        400,
        65,
        viTriChuot);

    veNut(
        cuaSo,
        font,
        "THOAT",
        300,
        570,
        400,
        65,
        viTriChuot);

    // --------------------------------------------------------
    // HUONG DAN
    // --------------------------------------------------------

    veChu(
        cuaSo,
        font,
        "CLICK CHUOT DE CHON",
        WINDOW_WIDTH / 2.0f,
        658,
        18,
        Color(150, 150, 150));

    // --------------------------------------------------------
    // DIEM GAN NHAT
    // --------------------------------------------------------

    veLichSu(
        cuaSo,
        font,
        lichSu);
}

// ============================================================
// VE BANG DIEM GAN NHAT
// ============================================================

void veLichSu(
    RenderWindow &cuaSo,
    Font &font,
    const vector<KetQua> &lichSu)
{
    const float COT_STT = 110;
    const float COT_CHE_DO = 300;
    const float COT_X = 510;
    const float COT_HOA = 600;
    const float COT_O = 690;
    const float COT_THOI_GIAN = 850;

    RectangleShape khung(
        Vector2f(900, 205));

    khung.setPosition(
        Vector2f(50, 685));

    khung.setFillColor(
        Color(38, 44, 63));

    khung.setOutlineThickness(2);

    khung.setOutlineColor(
        Color(90, 90, 100));

    cuaSo.draw(khung);

    veChu(
        cuaSo,
        font,
        "DIEM GAN NHAT",
        WINDOW_WIDTH / 2.0f,
        705,
        20,
        Color(255, 210, 50));

    if (lichSu.empty())
    {
        veChu(
            cuaSo,
            font,
            "CHUA CO DU LIEU",
            WINDOW_WIDTH / 2.0f,
            780,
            18,
            Color(150, 150, 150));

        return;
    }

    // --------------------------------------------------------
    // TIEU DE COT
    // --------------------------------------------------------

    Color mauTieuDe(150, 150, 150);

    float y = 738;

    veChu(cuaSo, font, "#", COT_STT, y, 16, mauTieuDe);
    veChu(cuaSo, font, "CHE DO", COT_CHE_DO, y, 16, mauTieuDe);
    veChu(cuaSo, font, "X", COT_X, y, 16, mauTieuDe);
    veChu(cuaSo, font, "HOA", COT_HOA, y, 16, mauTieuDe);
    veChu(cuaSo, font, "O", COT_O, y, 16, mauTieuDe);
    veChu(cuaSo, font, "THOI GIAN", COT_THOI_GIAN, y, 16, mauTieuDe);

    // --------------------------------------------------------
    // CAC DONG (MOI NHAT O TREN)
    // --------------------------------------------------------

    for (size_t i = 0; i < lichSu.size(); i++)
    {
        const KetQua &kq = lichSu[i];

        y = 768 + i * 26.0f;

        veChu(cuaSo, font, to_string(i + 1), COT_STT, y, 16, Color(220, 220, 220));
        veChu(cuaSo, font, tenCheDo(static_cast<GameMode>(kq.cheDo)), COT_CHE_DO, y, 16, Color(220, 220, 220));
        veChu(cuaSo, font, to_string(kq.diemX), COT_X, y, 16, Color(235, 55, 65));
        veChu(cuaSo, font, to_string(kq.diemHoa), COT_HOA, y, 16, Color(220, 220, 220));
        veChu(cuaSo, font, to_string(kq.diemO), COT_O, y, 16, Color(55, 105, 235));
        veChu(cuaSo, font, dinhDangThoiGian(kq.thoiGian), COT_THOI_GIAN, y, 16, Color(180, 180, 180));
    }
}

// ============================================================
// TEN CHE DO
// ============================================================

string tenCheDo(GameMode cheDo)
{
    switch (cheDo)
    {
    case PVP_3X3:
        return "2 NGUOI - BAN 3x3";

    case PVC_3X3:
        return "CHOI MAY - BAN 3x3";

    case PVP_5X5:
        return "2 NGUOI - BAN 5x5";

    case PVC_5X5:
        return "CHOI MAY - BAN 5x5";

    default:
        return "";
    }
}

// ============================================================
// VE BAN CO
// ============================================================

void veBanCo(
    RenderWindow &cuaSo,
    int kichThuoc)
{
    float o =
        BOARD_SIZE / kichThuoc;

    // --------------------------------------------------------
    // NEN
    // --------------------------------------------------------

    RectangleShape nen(
        Vector2f(
            BOARD_SIZE,
            BOARD_SIZE));

    nen.setPosition(
        Vector2f(
            BOARD_X,
            BOARD_Y));

    nen.setFillColor(
        Color(245, 245, 245));

    cuaSo.draw(nen);

    // --------------------------------------------------------
    // DUONG NGANG
    // --------------------------------------------------------

    for (int i = 1; i < kichThuoc; i++)
    {
        RectangleShape duong(
            Vector2f(
                BOARD_SIZE,
                5));

        duong.setPosition(
            Vector2f(
                BOARD_X,
                BOARD_Y + i * o));

        duong.setFillColor(
            Color(45, 45, 45));

        cuaSo.draw(duong);
    }

    // --------------------------------------------------------
    // DUONG DOC
    // --------------------------------------------------------

    for (int i = 1; i < kichThuoc; i++)
    {
        RectangleShape duong(
            Vector2f(
                5,
                BOARD_SIZE));

        duong.setPosition(
            Vector2f(
                BOARD_X + i * o,
                BOARD_Y));

        duong.setFillColor(
            Color(45, 45, 45));

        cuaSo.draw(duong);
    }
}

// ============================================================
// VE X
// ============================================================

void veX(
    RenderWindow &cuaSo,
    float x,
    float y,
    float kichThuoc)
{
    float tamX =
        x + kichThuoc / 2.0f;

    float tamY =
        y + kichThuoc / 2.0f;

    float doDai =
        kichThuoc * 0.65f;

    float doDay =
        10.0f;

    // --------------------------------------------------------
    // DUONG CHEO 1
    // --------------------------------------------------------

    RectangleShape duong1(
        Vector2f(
            doDai,
            doDay));

    duong1.setOrigin(
        Vector2f(
            doDai / 2.0f,
            doDay / 2.0f));

    duong1.setPosition(
        Vector2f(
            tamX,
            tamY));

    duong1.setRotation(
        degrees(45));

    duong1.setFillColor(
        Color(235, 55, 65));

    cuaSo.draw(duong1);

    // --------------------------------------------------------
    // DUONG CHEO 2
    // --------------------------------------------------------

    RectangleShape duong2(
        Vector2f(
            doDai,
            doDay));

    duong2.setOrigin(
        Vector2f(
            doDai / 2.0f,
            doDay / 2.0f));

    duong2.setPosition(
        Vector2f(
            tamX,
            tamY));

    duong2.setRotation(
        degrees(-45));

    duong2.setFillColor(
        Color(235, 55, 65));

    cuaSo.draw(duong2);
}

// ============================================================
// VE O
// ============================================================

void veO(
    RenderWindow &cuaSo,
    float x,
    float y,
    float kichThuoc)
{
    float banKinh =
        kichThuoc * 0.28f;

    CircleShape vongTron(
        banKinh);

    vongTron.setOrigin(
        Vector2f(
            banKinh,
            banKinh));

    vongTron.setPosition(
        Vector2f(
            x + kichThuoc / 2.0f,
            y + kichThuoc / 2.0f));

    vongTron.setFillColor(
        Color::Transparent);

    vongTron.setOutlineThickness(
        10);

    vongTron.setOutlineColor(
        Color(55, 105, 235));

    cuaSo.draw(vongTron);
}

// ============================================================
// VE QUAN CO
// ============================================================

void veQuanCo(
    RenderWindow &cuaSo,
    char ban[][MAX_SIZE],
    int kichThuoc)
{
    float o =
        BOARD_SIZE / kichThuoc;

    for (int i = 0; i < kichThuoc; i++)
    {
        for (int j = 0; j < kichThuoc; j++)
        {
            float x =
                BOARD_X + j * o;

            float y =
                BOARD_Y + i * o;

            if (ban[i][j] == 'X')
            {
                veX(
                    cuaSo,
                    x,
                    y,
                    o);
            }
            else if (ban[i][j] == 'O')
            {
                veO(
                    cuaSo,
                    x,
                    y,
                    o);
            }
        }
    }
}

// ============================================================
// LAY O TỪ VI TRI CHUOT
// ============================================================

bool layOClick(
    Vector2i viTriChuot,
    int kichThuoc,
    int &hang,
    int &cot)
{
    float o =
        BOARD_SIZE / kichThuoc;

    float x =
        static_cast<float>(
            viTriChuot.x);

    float y =
        static_cast<float>(
            viTriChuot.y);

    if (x < BOARD_X ||
        x >= BOARD_X + BOARD_SIZE)
    {
        return false;
    }

    if (y < BOARD_Y ||
        y >= BOARD_Y + BOARD_SIZE)
    {
        return false;
    }

    cot =
        static_cast<int>(
            (x - BOARD_X) / o);

    hang =
        static_cast<int>(
            (y - BOARD_Y) / o);

    return true;
}

// ============================================================
// VE THONG TIN NGUOI CHOI
// ============================================================

void veThongTinNguoiChoi(
    RenderWindow &cuaSo,
    Font &font,
    GameMode cheDo,
    char luot)
{
    // --------------------------------------------------------
    // KHUNG BEN TRAI
    // --------------------------------------------------------

    RectangleShape khungTrai(
        Vector2f(170, 85));

    khungTrai.setPosition(
        Vector2f(15, 175));

    khungTrai.setFillColor(
        Color(38, 44, 63));

    khungTrai.setOutlineThickness(2);

    khungTrai.setOutlineColor(
        luot == 'X'
            ? Color(235, 55, 65)
            : Color(90, 90, 100));

    cuaSo.draw(khungTrai);

    if (cheDo == PVC_3X3 ||
        cheDo == PVC_5X5)
    {
        veChu(
            cuaSo,
            font,
            "BAN",
            100,
            195,
            18,
            Color(220, 220, 220));

        veChu(
            cuaSo,
            font,
            "X",
            100,
            230,
            34,
            Color(235, 55, 65));
    }
    else
    {
        veChu(
            cuaSo,
            font,
            "NGUOI CHOI 1",
            100,
            195,
            16,
            Color(220, 220, 220));

        veChu(
            cuaSo,
            font,
            "X",
            100,
            230,
            34,
            Color(235, 55, 65));
    }

    // --------------------------------------------------------
    // KHUNG BEN PHAI
    // --------------------------------------------------------

    RectangleShape khungPhai(
        Vector2f(170, 85));

    khungPhai.setPosition(
        Vector2f(815, 175));

    khungPhai.setFillColor(
        Color(38, 44, 63));

    khungPhai.setOutlineThickness(2);

    khungPhai.setOutlineColor(
        luot == 'O'
            ? Color(55, 105, 235)
            : Color(90, 90, 100));

    cuaSo.draw(khungPhai);

    if (cheDo == PVC_3X3 ||
        cheDo == PVC_5X5)
    {
        veChu(
            cuaSo,
            font,
            "MAY",
            900,
            195,
            18,
            Color(220, 220, 220));

        veChu(
            cuaSo,
            font,
            "O",
            900,
            230,
            34,
            Color(55, 105, 235));
    }
    else
    {
        veChu(
            cuaSo,
            font,
            "NGUOI CHOI 2",
            900,
            195,
            16,
            Color(220, 220, 220));

        veChu(
            cuaSo,
            font,
            "O",
            900,
            230,
            34,
            Color(55, 105, 235));
    }
}

// ============================================================
// BAT DAU CHE DO
// ============================================================

void batDauCheDo(
    GameMode mode,
    GameMode &cheDo,
    int &kichThuoc,
    bool &choiVoiMay,
    char ban[][MAX_SIZE],
    bool &gameKetThuc,
    char &luot,
    int &diemX,
    int &diemO,
    int &diemHoa,
    string &thongBao)
{
    cheDo = mode;

    if (mode == PVP_3X3 ||
        mode == PVC_3X3)
    {
        kichThuoc = 3;
    }
    else
    {
        kichThuoc = 5;
    }

    if (mode == PVC_3X3 ||
        mode == PVC_5X5)
    {
        choiVoiMay = true;
    }
    else
    {
        choiVoiMay = false;
    }

    khoiTaoBan(
        ban,
        kichThuoc);

    gameKetThuc = false;

    luot = 'X';

    diemX = 0;
    diemO = 0;
    diemHoa = 0;

    thongBao =
        "LUOT CUA X";
}

// ============================================================
// MAIN
// ============================================================

int main()
{
    srand(
        static_cast<unsigned int>(
            time(nullptr)));

    // ========================================================
    // TAO CUA SO
    // ========================================================

    RenderWindow cuaSo(
        VideoMode({static_cast<unsigned int>(
                       WINDOW_WIDTH),
                   static_cast<unsigned int>(
                       WINDOW_HEIGHT)}),
        "TIC TAC TOE - C++ SFML");

    cuaSo.setFramerateLimit(60);

    // ========================================================
    // FONT
    // ========================================================

    Font font;

    bool coFont = false;

    if (font.openFromFile(
            "/System/Library/Fonts/Supplemental/Arial.ttf"))
    {
        coFont = true;
    }
    else if (font.openFromFile(
                 "/Library/Fonts/Arial.ttf"))
    {
        coFont = true;
    }

    if (!coFont)
    {
        cout << "Khong tim thay font Arial tren Mac.\n";
        return 1;
    }

    // ========================================================
    // BAN CO
    // ========================================================

    char ban[MAX_SIZE][MAX_SIZE];

    // ========================================================
    // TRANG THAI
    // ========================================================

    GameMode cheDo = MENU;

    int kichThuoc = 3;

    bool choiVoiMay = false;

    bool gameKetThuc = false;

    char luot = 'X';

    // ========================================================
    // DIEM SO
    // ========================================================

    int diemX = 0;
    int diemO = 0;
    int diemHoa = 0;

    // ========================================================
    // THONG BAO
    // ========================================================

    string thongBao =
        "LUOT CUA X";

    // ========================================================
    // LICH SU DIEM
    // ========================================================

    vector<KetQua> lichSu =
        docKetQuaGanNhat(SO_KET_QUA_HIEN);

    khoiTaoBan(
        ban,
        kichThuoc);

    // ========================================================
    // VONG LAP CHINH
    // ========================================================

    while (cuaSo.isOpen())
    {
        Vector2i viTriChuot =
            Mouse::getPosition(cuaSo);

        // ====================================================
        // XU LY SU KIEN
        // ====================================================

        while (auto suKien =
                   cuaSo.pollEvent())
        {
            // ------------------------------------------------
            // DONG CUA SO
            // ------------------------------------------------

            if (suKien->is<Event::Closed>())
            {
                luuKetQua(
                    cheDo,
                    diemX,
                    diemO,
                    diemHoa);

                cuaSo.close();
            }

            // ------------------------------------------------
            // PHIM ESC
            // ------------------------------------------------

            if (auto *phim =
                    suKien->getIf<
                        Event::KeyPressed>())
            {
                if (phim->scancode ==
                    Keyboard::Scancode::Escape)
                {
                    if (cheDo != MENU)
                    {
                        luuKetQua(
                            cheDo,
                            diemX,
                            diemO,
                            diemHoa);

                        lichSu =
                            docKetQuaGanNhat(SO_KET_QUA_HIEN);

                        cheDo = MENU;
                        gameKetThuc = false;

                        diemX = 0;
                        diemO = 0;
                        diemHoa = 0;
                    }
                }
            }

            // ------------------------------------------------
            // CLICK CHUOT
            // ------------------------------------------------

            if (auto *click =
                    suKien->getIf<
                        Event::MouseButtonPressed>())
            {
                if (click->button !=
                    Mouse::Button::Left)
                {
                    continue;
                }

                int mouseX =
                    click->position.x;

                int mouseY =
                    click->position.y;

                // ====================================================
                // MENU
                // ====================================================

                if (cheDo == MENU)
                {
                    // -----------------------------------------------
                    // 2 NGUOI 3x3
                    // -----------------------------------------------

                    if (mouseX >= 300 &&
                        mouseX <= 700 &&
                        mouseY >= 190 &&
                        mouseY <= 255)
                    {
                        batDauCheDo(
                            PVP_3X3,
                            cheDo,
                            kichThuoc,
                            choiVoiMay,
                            ban,
                            gameKetThuc,
                            luot,
                            diemX,
                            diemO,
                            diemHoa,
                            thongBao);
                    }

                    // -----------------------------------------------
                    // MAY 3x3
                    // -----------------------------------------------

                    else if (
                        mouseX >= 300 &&
                        mouseX <= 700 &&
                        mouseY >= 275 &&
                        mouseY <= 340)
                    {
                        batDauCheDo(
                            PVC_3X3,
                            cheDo,
                            kichThuoc,
                            choiVoiMay,
                            ban,
                            gameKetThuc,
                            luot,
                            diemX,
                            diemO,
                            diemHoa,
                            thongBao);
                    }

                    // -----------------------------------------------
                    // 2 NGUOI 5x5
                    // -----------------------------------------------

                    else if (
                        mouseX >= 300 &&
                        mouseX <= 700 &&
                        mouseY >= 360 &&
                        mouseY <= 425)
                    {
                        batDauCheDo(
                            PVP_5X5,
                            cheDo,
                            kichThuoc,
                            choiVoiMay,
                            ban,
                            gameKetThuc,
                            luot,
                            diemX,
                            diemO,
                            diemHoa,
                            thongBao);
                    }

                    // -----------------------------------------------
                    // MAY 5x5
                    // -----------------------------------------------

                    else if (
                        mouseX >= 300 &&
                        mouseX <= 700 &&
                        mouseY >= 445 &&
                        mouseY <= 510)
                    {
                        batDauCheDo(
                            PVC_5X5,
                            cheDo,
                            kichThuoc,
                            choiVoiMay,
                            ban,
                            gameKetThuc,
                            luot,
                            diemX,
                            diemO,
                            diemHoa,
                            thongBao);
                    }

                    // -----------------------------------------------
                    // THOAT
                    // -----------------------------------------------

                    else if (
                        mouseX >= 300 &&
                        mouseX <= 700 &&
                        mouseY >= 570 &&
                        mouseY <= 635)
                    {
                        cuaSo.close();
                    }
                }

                // ====================================================
                // TRONG GAME
                // ====================================================

                else
                {
                    // ------------------------------------------------
                    // NUT MENU
                    // ------------------------------------------------

                    if (
                        mouseX >= 35 &&
                        mouseX <= 185 &&
                        mouseY >= 810 &&
                        mouseY <= 870)
                    {
                        luuKetQua(
                            cheDo,
                            diemX,
                            diemO,
                            diemHoa);

                        lichSu =
                            docKetQuaGanNhat(SO_KET_QUA_HIEN);

                        cheDo = MENU;

                        gameKetThuc = false;

                        diemX = 0;
                        diemO = 0;
                        diemHoa = 0;
                    }

                    // ------------------------------------------------
                    // NUT CHOI LAI
                    // ------------------------------------------------

                    else if (
                        mouseX >= 815 &&
                        mouseX <= 965 &&
                        mouseY >= 810 &&
                        mouseY <= 870)
                    {
                        khoiTaoBan(
                            ban,
                            kichThuoc);

                        gameKetThuc = false;

                        luot = 'X';

                        thongBao =
                            "LUOT CUA X";
                    }

                    // ------------------------------------------------
                    // NEU GAME CHUA KET THUC
                    // ------------------------------------------------

                    else if (!gameKetThuc)
                    {
                        int hang;
                        int cot;

                        if (layOClick(
                                click->position,
                                kichThuoc,
                                hang,
                                cot))
                        {
                            if (oTrong(
                                    ban,
                                    hang,
                                    cot,
                                    kichThuoc))
                            {
                                // =================================================
                                // CHE DO 2 NGUOI
                                // =================================================

                                if (!choiVoiMay)
                                {
                                    // ---------------------------------------------
                                    // XU LY LUOT X / O
                                    // ---------------------------------------------

                                    ban[hang][cot] =
                                        luot;

                                    // ---------------------------------------------
                                    // KIEM TRA THANG
                                    // ---------------------------------------------

                                    if (kiemTraThang(
                                            ban,
                                            kichThuoc,
                                            luot))
                                    {
                                        if (luot == 'X')
                                        {
                                            diemX++;

                                            thongBao =
                                                "X THANG!";
                                        }
                                        else
                                        {
                                            diemO++;

                                            thongBao =
                                                "O THANG!";
                                        }

                                        gameKetThuc = true;
                                    }

                                    // ---------------------------------------------
                                    // KIEM TRA HOA
                                    // ---------------------------------------------

                                    else if (
                                        kiemTraHoa(
                                            ban,
                                            kichThuoc))
                                    {
                                        diemHoa++;

                                        thongBao =
                                            "HOA!";

                                        gameKetThuc =
                                            true;
                                    }

                                    // ---------------------------------------------
                                    // CHUYEN LUOT X <-> O
                                    // ---------------------------------------------

                                    else
                                    {
                                        if (luot == 'X')
                                        {
                                            luot = 'O';

                                            thongBao =
                                                "LUOT CUA O";
                                        }
                                        else
                                        {
                                            luot = 'X';

                                            thongBao =
                                                "LUOT CUA X";
                                        }
                                    }
                                }

                                // =================================================
                                // CHE DO CHOI VOI MAY
                                // =================================================

                                else
                                {
                                    // ---------------------------------------------
                                    // NGUOI CHOI LUON LA X
                                    // ---------------------------------------------

                                    ban[hang][cot] =
                                        'X';

                                    // ---------------------------------------------
                                    // X THANG
                                    // ---------------------------------------------

                                    if (kiemTraThang(
                                            ban,
                                            kichThuoc,
                                            'X'))
                                    {
                                        diemX++;

                                        thongBao =
                                            "BAN THANG!";

                                        gameKetThuc =
                                            true;
                                    }

                                    // ---------------------------------------------
                                    // HOA
                                    // ---------------------------------------------

                                    else if (
                                        kiemTraHoa(
                                            ban,
                                            kichThuoc))
                                    {
                                        diemHoa++;

                                        thongBao =
                                            "HOA!";

                                        gameKetThuc =
                                            true;
                                    }

                                    // ---------------------------------------------
                                    // MAY DI
                                    // ---------------------------------------------

                                    else
                                    {
                                        mayDi(
                                            ban,
                                            kichThuoc);

                                        // -----------------------------------------
                                        // MAY THANG
                                        // -----------------------------------------

                                        if (kiemTraThang(
                                                ban,
                                                kichThuoc,
                                                'O'))
                                        {
                                            diemO++;

                                            thongBao =
                                                "MAY THANG!";

                                            gameKetThuc =
                                                true;
                                        }

                                        // -----------------------------------------
                                        // HOA
                                        // -----------------------------------------

                                        else if (
                                            kiemTraHoa(
                                                ban,
                                                kichThuoc))
                                        {
                                            diemHoa++;

                                            thongBao =
                                                "HOA!";

                                            gameKetThuc =
                                                true;
                                        }
                                        else
                                        {
                                            thongBao =
                                                "LUOT CUA X";
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // ====================================================
        // VE GIAO DIEN
        // ====================================================

        if (cheDo == MENU)
        {
            veMenu(
                cuaSo,
                font,
                viTriChuot,
                lichSu);
        }
        else
        {
            cuaSo.clear(
                Color(24, 29, 44));

            // ------------------------------------------------
            // TIEU DE
            // ------------------------------------------------

            veChu(
                cuaSo,
                font,
                "TIC TAC TOE",
                WINDOW_WIDTH / 2.0f,
                38,
                42,
                Color(255, 210, 50));

            // ------------------------------------------------
            // CHE DO
            // ------------------------------------------------

            veChu(
                cuaSo,
                font,
                tenCheDo(cheDo),
                WINDOW_WIDTH / 2.0f,
                80,
                20,
                Color(180, 180, 180));

            // ------------------------------------------------
            // DIEM SO
            // ------------------------------------------------

            veChu(
                cuaSo,
                font,
                "X: " +
                    to_string(diemX),
                120,
                115,
                21,
                Color(235, 55, 65));

            veChu(
                cuaSo,
                font,
                "HOA: " +
                    to_string(diemHoa),
                500,
                115,
                21,
                Color(220, 220, 220));

            veChu(
                cuaSo,
                font,
                "O: " +
                    to_string(diemO),
                880,
                115,
                21,
                Color(55, 105, 235));

            // ------------------------------------------------
            // THONG BAO LUOT
            // ------------------------------------------------

            Color mauThongBao =
                Color::White;

            if (thongBao == "LUOT CUA X")
            {
                mauThongBao =
                    Color(235, 55, 65);
            }
            else if (thongBao == "LUOT CUA O")
            {
                mauThongBao =
                    Color(55, 105, 235);
            }
            else if (
                thongBao == "X THANG!" ||
                thongBao == "BAN THANG!")
            {
                mauThongBao =
                    Color(255, 210, 50);
            }
            else if (thongBao == "O THANG!" ||
                     thongBao == "MAY THANG!")
            {
                mauThongBao =
                    Color(255, 210, 50);
            }

            veChu(
                cuaSo,
                font,
                thongBao,
                WINDOW_WIDTH / 2.0f,
                145,
                25,
                mauThongBao);

            // ------------------------------------------------
            // THONG TIN X / O
            // ------------------------------------------------

            veThongTinNguoiChoi(
                cuaSo,
                font,
                cheDo,
                luot);

            // ------------------------------------------------
            // BAN CO
            // ------------------------------------------------

            veBanCo(
                cuaSo,
                kichThuoc);

            // ------------------------------------------------
            // QUAN CO
            // ------------------------------------------------

            veQuanCo(
                cuaSo,
                ban,
                kichThuoc);

            // ------------------------------------------------
            // NUT MENU
            // ------------------------------------------------

            veNut(
                cuaSo,
                font,
                "MENU",
                35,
                810,
                150,
                60,
                viTriChuot);

            // ------------------------------------------------
            // NUT CHOI LAI
            // ------------------------------------------------

            veNut(
                cuaSo,
                font,
                "CHOI LAI",
                815,
                810,
                150,
                60,
                viTriChuot);

            // ------------------------------------------------
            // HUONG DAN
            // ------------------------------------------------

            veChu(
                cuaSo,
                font,
                "ESC = MENU",
                WINDOW_WIDTH / 2.0f,
                845,
                17,
                Color(150, 150, 150));
        }

        // ====================================================
        // HIEN THI
        // ====================================================

        cuaSo.display();
    }

    return 0;
}