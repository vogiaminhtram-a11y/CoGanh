#include<iostream>
#include<vector>
#include<cstdlib>
#include<ctime>
#include<iomanip>
#include<algorithm>
#include<string>
#include<utility>
#include<fstream>
using namespace std;

struct NuocDi{
    int r1, c1, r2, c2;
};

struct BangChungO{
    long long soLanDiVao = 0;              // so lan quan ta that su di vao o nay
    long long soLanGanhSauKhiVao = 0;      // so lan vua di vao o nay thi ganh duoc doi thu
    long long tongQuanBiGanh = 0;          // tong so quan doi thu bi ganh tai o nay
};

struct SuKienGanh{
    int van = 0;
    int luot = 0;
    int player = 0;
    int tuR = 0, tuC = 0;                  // vi tri quan ta truoc khi di
    int denR = 0, denC = 0;                // o quan ta di vao
    vector<pair<int, int>> quanDichBiGanh; // vi tri quan doi thu truoc khi bi an
};

struct ThongKeO{
    long long lanxet = 0;
    long long tongGanh = 0;
    long long tongChet = 0;
};

struct XepHangO{
    int r = 0, c = 0;
    long long lanxet = 0;
    long long tongGanh = 0;
    long long tongChet = 0;
    long long diem = 0;
};

enum BotType{
    BOT_RANDOM,
    BOT_TOP_AWARE
};

struct KetQuaSoSanh{
    int blueWin = 0;
    int redWin = 0;
    int hoa = 0;
    long long blueAnQuan = 0;
    long long redAnQuan = 0;
};

class banco{
private:
    int board[5][5];

public:
    struct ThongKe{
        bool hople;
        int soQuanGanh;
        int soQuanChet;
    };

    void init(){
        for(int i = 0; i < 5; i++){
            for(int j = 0; j < 5; j++){
                board[i][j] = 0;
            }
        }

        // Blue
        for(int j = 0; j < 5; j++){
            board[0][j] = 1;
        }
        board[1][0] = 1;
        board[1][4] = 1;
        board[2][4] = 1;

        // Red
        for(int j = 0; j < 5; j++){
            board[4][j] = -1;
        }
        board[2][0] = -1;
        board[3][0] = -1;
        board[3][4] = -1;
    }

    bool insideBoard(int r, int c){
        return r >= 0 && r < 5 && c >= 0 && c < 5;
    }

    bool nextMove(int r1, int c1, int r2, int c2){
        if(!insideBoard(r1, c1) || !insideBoard(r2, c2)) return false;

        int dr = r1 - r2;
        int dc = c1 - c2;
        if(dr < 0) dr = -dr;
        if(dc < 0) dc = -dc;

        // Khong duoc dung yen tai cho
        if(dr == 0 && dc == 0) return false;

        // Di ngang hoac doc sang o ke ben
        if(dr + dc == 1) return true;

        // Di cheo: chi cac o co duong cheo moi duoc di cheo
        if(dr == 1 && dc == 1 && (r1 + c1) % 2 == 0) return true;

        return false;
    }

    bool validMove(int r1, int c1, int r2, int c2, int player){
        if(!insideBoard(r1, c1) || !insideBoard(r2, c2)) return false;
        if(board[r1][c1] != player) return false;
        if(board[r2][c2] != 0) return false;
        if(!nextMove(r1, c1, r2, c2)) return false;
        return true;
    }

    bool move(int r1, int c1, int r2, int c2, int player){
        if(!validMove(r1, c1, r2, c2, player)) return false;
        board[r2][c2] = board[r1][c1];
        board[r1][c1] = 0;
        return true;
    }

    vector<pair<int, int>> LayDanhSachQuanBiGanh(int r, int c, int player){
        vector<pair<int, int>> ds;
        int enemy = -player;

        auto themCapNeuGanh = [&](int rA, int cA, int rB, int cB){
            if(insideBoard(rA, cA) && insideBoard(rB, cB)){
                if(board[rA][cA] == enemy && board[rB][cB] == enemy){
                    ds.push_back({rA, cA});
                    ds.push_back({rB, cB});
                }
            }
        };

        // Trai - phai
        themCapNeuGanh(r, c - 1, r, c + 1);
        // Tren - duoi
        themCapNeuGanh(r - 1, c, r + 1, c);
        // Chi cac o co duong cheo moi duoc xet ganh cheo
        if((r + c) % 2 == 0){
            themCapNeuGanh(r - 1, c - 1, r + 1, c + 1);
            themCapNeuGanh(r - 1, c + 1, r + 1, c - 1);
        }
        return ds;
    }

    vector<pair<int, int>> ganhVaTraVeDanhSach(int r, int c, int player){
        vector<pair<int, int>> ds = LayDanhSachQuanBiGanh(r, c, player);

        for(size_t i = 0; i < ds.size(); i++){
            int rr = ds[i].first;
            int cc = ds[i].second;
            board[rr][cc] = player;
        }

        return ds;
    }

    void ganh(int r, int c, int player){
        ganhVaTraVeDanhSach(r, c, player);
    }

    bool laHangXom(int r1, int c1, int r2, int c2){
        if(!insideBoard(r1, c1) || !insideBoard(r2, c2)) return false;
        return nextMove(r1, c1, r2, c2);
    }

    void dfsNhom(int r, int c, int player, bool visited[5][5], vector<pair<int, int>> &nhom, bool &coLoThoat){
        visited[r][c] = true;
        nhom.push_back({r, c});

        for(int nr = 0; nr < 5; nr++){
            for(int nc = 0; nc < 5; nc++){
                if(!laHangXom(r, c, nr, nc)) continue;

                if(board[nr][nc] == 0){
                    coLoThoat = true;
                }
                else if(board[nr][nc] == player && !visited[nr][nc]){
                    dfsNhom(nr, nc, player, visited, nhom, coLoThoat);
                }
            }
        }
    }

    // Tim va xoa cac quan doi thu bi vay/chet
    void vay_chet(int player){
        int enemy = -player;
        bool visited[5][5] = {};
        vector<pair<int, int>> captured;

        for(int i = 0; i < 5; i++){
            for(int j = 0; j < 5; j++){
                if(board[i][j] != enemy || visited[i][j]) continue;

                vector<pair<int, int>> nhom;
                bool coLoThoat = false;

                dfsNhom(i, j, enemy, visited, nhom, coLoThoat);

                if(!coLoThoat){
                    for(size_t k = 0; k < nhom.size(); k++){
                        captured.push_back(nhom[k]);
                    }
                }
            }
        }

        for(size_t k = 0; k < captured.size(); k++){
            int r = captured[k].first;
            int c = captured[k].second;
            board[r][c] = player;
        }
    }

    // Khi vua di chuyen xong lap tuc kiem tra ganh hoac vay/chet
    bool move_and_capture(int r1, int c1, int r2, int c2, int player){
        if(!move(r1, c1, r2, c2, player)) return false;
        ganh(r2, c2, player);
        vay_chet(player);
        return true;
    }

    bool move_and_capture_log(int r1, int c1, int r2, int c2, int player,
                              BangChungO bangChung[5][5],
                              vector<SuKienGanh> &lichSuGanh,
                              int van, int luot){
        if(!move(r1, c1, r2, c2, player)) return false;

        // Ghi nhan rang quan ta da that su di vao o (r2, c2)
        bangChung[r2][c2].soLanDiVao++;

        // Lay vi tri quan dich truoc khi bi xoa khoi ban co
        vector<pair<int, int>> biGanh = ganhVaTraVeDanhSach(r2, c2, player);

        if(!biGanh.empty()){
            bangChung[r2][c2].soLanGanhSauKhiVao++;
            bangChung[r2][c2].tongQuanBiGanh += (long long)biGanh.size();

            SuKienGanh sk;
            sk.van = van;
            sk.luot = luot;
            sk.player = player;
            sk.tuR = r1;
            sk.tuC = c1;
            sk.denR = r2;
            sk.denC = c2;
            sk.quanDichBiGanh = biGanh;
            lichSuGanh.push_back(sk);
        }

        vay_chet(player);
        return true;
    }

    int demSoQuanBiGanh(int r, int c, int player){
        return (int)LayDanhSachQuanBiGanh(r, c, player).size();
    }

    int demSoQuanBiVayChet(int player){
        int enemy = -player;
        int dem = 0;
        bool visited[5][5] = {};

        for(int i = 0; i < 5; i++){
            for(int j = 0; j < 5; j++){
                if(board[i][j] != enemy || visited[i][j]) continue;

                vector<pair<int, int>> nhom;
                bool coLoThoat = false;

                dfsNhom(i, j, enemy, visited, nhom, coLoThoat);

                if(!coLoThoat){
                    dem += (int)nhom.size();
                }
            }
        }

        return dem;
    }

    ThongKe PhanTichNuocDi(int r1, int c1, int r2, int c2, int player){
        ThongKe kq;
        kq.hople = false;
        kq.soQuanGanh = 0;
        kq.soQuanChet = 0;

        banco temp = *this;
        if(!temp.move(r1, c1, r2, c2, player)) return kq;

        kq.hople = true;
        kq.soQuanGanh = temp.demSoQuanBiGanh(r2, c2, player);
        temp.ganh(r2, c2, player);
        kq.soQuanChet = temp.demSoQuanBiVayChet(player);

        return kq;
    }

    // Dem so quan hien tai tren ban co
    int demQuan(int player){
        int dem = 0;
        for(int i = 0; i < 5; i++){
            for(int j = 0; j < 5; j++){
                if(board[i][j] == player) dem++;
            }
        }
        return dem;
    }

    vector<NuocDi> LayTatCaNuocDiHopLe(int player){
        vector<NuocDi> ds;

        for(int r1 = 0; r1 < 5; r1++){
            for(int c1 = 0; c1 < 5; c1++){
                if(board[r1][c1] != player) continue;

                for(int r2 = 0; r2 < 5; r2++){
                    for(int c2 = 0; c2 < 5; c2++){
                        if(validMove(r1, c1, r2, c2, player)){
                            ds.push_back({r1, c1, r2, c2});
                        }
                    }
                }
            }
        }

        return ds;
    }
};

class PhanTichChienLuoc{
public:
    static string TenBot(BotType bot){
        if(bot == BOT_TOP_AWARE) return "Top-Aware";
        return "Random";
    }

    static void CapNhapThongKeTrangThai(banco &b, int player, ThongKeO stat[5][5]){
        vector<NuocDi> ds = b.LayTatCaNuocDiHopLe(player);

        for(size_t i = 0; i < ds.size(); i++){
            NuocDi mv = ds[i];
            banco::ThongKe kq = b.PhanTichNuocDi(mv.r1, mv.c1, mv.r2, mv.c2, player);

            if(kq.hople){
                stat[mv.r2][mv.c2].lanxet++;
                stat[mv.r2][mv.c2].tongGanh += kq.soQuanGanh;
                stat[mv.r2][mv.c2].tongChet += kq.soQuanChet;
            }
        }
    }

    static vector<XepHangO> LayTopO(ThongKeO stat[5][5], int topK){
        vector<XepHangO> ds;

        for(int i = 0; i < 5; i++){
            for(int j = 0; j < 5; j++){
                XepHangO x;
                x.r = i;
                x.c = j;
                x.lanxet = stat[i][j].lanxet;
                x.tongGanh = stat[i][j].tongGanh;
                x.tongChet = stat[i][j].tongChet;
                x.diem = x.tongGanh + x.tongChet;
                ds.push_back(x);
            }
        }

        sort(ds.begin(), ds.end(), [](const XepHangO &a, const XepHangO &b){
            if(a.diem != b.diem) return a.diem > b.diem;
            if(a.tongGanh != b.tongGanh) return a.tongGanh > b.tongGanh;
            if(a.tongChet != b.tongChet) return a.tongChet > b.tongChet;
            return a.lanxet > b.lanxet;
        });

        if((int)ds.size() > topK) ds.resize(topK);
        return ds;
    }

    static bool LaOThuocTop(int r, int c, const vector<XepHangO> &topO){
        for(size_t i = 0; i < topO.size(); i++){
            if(topO[i].r == r && topO[i].c == c) return true;
        }
        return false;
    }

    static NuocDi ChonNuocDiRandom(banco &b, int player){
        vector<NuocDi> ds = b.LayTatCaNuocDiHopLe(player);
        int idx = rand() % ds.size();
        return ds[idx];
    }

    static int GiaTriAnQuanNgay(banco &b, const NuocDi &mv, int player){
        banco::ThongKe kq = b.PhanTichNuocDi(mv.r1, mv.c1, mv.r2, mv.c2, player);
        if(!kq.hople) return -1;
        return kq.soQuanGanh + kq.soQuanChet;
    }

    static int MaxAnQuanNgay(banco &b, int player){
        vector<NuocDi> ds = b.LayTatCaNuocDiHopLe(player);
        int best = 0;

        for(size_t i = 0; i < ds.size(); i++){
            int val = GiaTriAnQuanNgay(b, ds[i], player);
            if(val > best) best = val;
        }

        return best;
    }

    static bool CoTheDiVaoTopOLuotSau(banco &b, int r, int c, int player, const vector<XepHangO> &topO){
        for(size_t i = 0; i < topO.size(); i++){
            if(b.validMove(r, c, topO[i].r, topO[i].c, player)) return true;
        }
        return false;
    }

    static long long DiemThongKeO(ThongKeO stat[5][5], int r, int c){
        return stat[r][c].tongGanh + stat[r][c].tongChet;
    }

    static long long DiemTrungBinhO_x1000(ThongKeO stat[5][5], int r, int c){
        if(stat[r][c].lanxet == 0) return 0;
        return 1000LL * (stat[r][c].tongGanh + stat[r][c].tongChet) / stat[r][c].lanxet;
    }

    static long long TinhDiemNuocDiTopAware(banco &b,
                                            const NuocDi &mv,
                                            int player,
                                            ThongKeO stat[5][5],
                                            const vector<XepHangO> &topO){
        banco::ThongKe kq = b.PhanTichNuocDi(mv.r1, mv.c1, mv.r2, mv.c2, player);
        if(!kq.hople) return -1000000000000LL;

        banco temp = b;
        int soDichTruoc = temp.demQuan(-player);
        temp.move_and_capture(mv.r1, mv.c1, mv.r2, mv.c2, player);
        int soDichSau = temp.demQuan(-player);

        int anThat = soDichTruoc - soDichSau;
        int doiThuAnToiDa = MaxAnQuanNgay(temp, -player);
        int taAnTiepToiDa = MaxAnQuanNgay(temp, player);

        bool vaoTop = LaOThuocTop(mv.r2, mv.c2, topO);
        bool oChuanBiTop = CoTheDiVaoTopOLuotSau(temp, mv.r2, mv.c2, player, topO);

        long long diemO = DiemThongKeO(stat, mv.r2, mv.c2);
        long long tbO_x1000 = DiemTrungBinhO_x1000(stat, mv.r2, mv.c2);
        int soNuocDiSau = (int)temp.LayTatCaNuocDiHopLe(player).size();

        long long score = 0;

        // 1. Uu tien an quan that su ngay lap tuc.
        score += 120000LL * anThat;

        // 2. Uu tien rieng cho ganh ngay vi day la bang chung chinh cua project.
        score += 90000LL * kq.soQuanGanh;

        // 3. Vay/chet cung quan trong nhung cho trong so thap hon ganh mot chut.
        score += 70000LL * kq.soQuanChet;

        // 4. Uu tien di vao o TOP da hoc duoc tu giai doan thong ke.
        if(vaoTop) score += 25000LL;

        // 5. Neu chua vao TOP nhung dang dung o o co the vao TOP o luot sau, xem la nuoc chuan bi.
        if(oChuanBiTop) score += 18000LL;

        // 6. Diem lich su cua o dich: tong tiem nang va hieu suat trung binh.
        score += 3LL * diemO;
        score += 30LL * tbO_x1000;

        // 7. Uu tien vi tri co do co dong cao sau khi di.
        score += 300LL * soNuocDiSau;

        // 8. Tru diem neu sau khi di, doi thu co the an lai ngay.
        score -= 45000LL * doiThuAnToiDa;

        // 9. Cong nhe neu sau khi di, ta van co tiem nang an tiep o luot sau.
        score += 25000LL * taAnTiepToiDa;

        return score;
    }

    static NuocDi ChonNuocDiTopAware(banco &b,
                                     int player,
                                     ThongKeO stat[5][5],
                                     const vector<XepHangO> &topO){
        vector<NuocDi> ds = b.LayTatCaNuocDiHopLe(player);
        long long bestScore = -1000000000000LL;
        vector<NuocDi> bestMoves;

        for(size_t i = 0; i < ds.size(); i++){
            long long score = TinhDiemNuocDiTopAware(b, ds[i], player, stat, topO);

            if(score > bestScore){
                bestScore = score;
                bestMoves.clear();
                bestMoves.push_back(ds[i]);
            }
            else if(score == bestScore){
                bestMoves.push_back(ds[i]);
            }
        }

        int idx = rand() % bestMoves.size();
        return bestMoves[idx];
    }

    static NuocDi ChonNuocDiTheoBot(banco &b,
                                    int player,
                                    BotType bot,
                                    ThongKeO stat[5][5],
                                    const vector<XepHangO> &topO){
        if(bot == BOT_TOP_AWARE){
            return ChonNuocDiTopAware(b, player, stat, topO);
        }
        return ChonNuocDiRandom(b, player);
    }
};

class MoPhong{
public:
    static bool choiMotVanBot(banco &b,
                              BotType blueBot,
                              BotType redBot,
                              ThongKeO BlueStat[5][5],
                              ThongKeO RedStat[5][5],
                              const vector<XepHangO> &BlueTopO,
                              const vector<XepHangO> &RedTopO,
                              BangChungO BlueBangChung[5][5],
                              BangChungO RedBangChung[5][5],
                              vector<SuKienGanh> &lichSuGanh,
                              int van,
                              int &winner,
                              long long &blueAnQuan,
                              long long &redAnQuan,
                              bool capNhatThongKe){
        b.init();
        int player = 1; // Blue di truoc
        int luot = 1;
        int soLanLienTiepKoAnQuan = 0;
        const int gioi_han_hoa = 300;

        while(true){
            vector<NuocDi> ds = b.LayTatCaNuocDiHopLe(player);
            if(ds.empty()){
                winner = -player;
                return true;
            }

            if(capNhatThongKe){
                if(player == 1){
                    PhanTichChienLuoc::CapNhapThongKeTrangThai(b, player, BlueStat);
                }
                else{
                    PhanTichChienLuoc::CapNhapThongKeTrangThai(b, player, RedStat);
                }
            }

            NuocDi mv;
            if(player == 1){
                mv = PhanTichChienLuoc::ChonNuocDiTheoBot(b, player, blueBot, BlueStat, BlueTopO);
            }
            else{
                mv = PhanTichChienLuoc::ChonNuocDiTheoBot(b, player, redBot, RedStat, RedTopO);
            }

            int dichTruoc = b.demQuan(-player);

            if(player == 1){
                b.move_and_capture_log(mv.r1, mv.c1, mv.r2, mv.c2, player,
                                       BlueBangChung, lichSuGanh, van, luot);
            }
            else{
                b.move_and_capture_log(mv.r1, mv.c1, mv.r2, mv.c2, player,
                                       RedBangChung, lichSuGanh, van, luot);
            }

            int dichSau = b.demQuan(-player);
            int soQuanVuaAn = dichTruoc - dichSau;

            if(player == 1) blueAnQuan += soQuanVuaAn;
            else redAnQuan += soQuanVuaAn;

            if(b.demQuan(-player) == 0){
                winner = player;
                return true;
            }

            if(soQuanVuaAn > 0) soLanLienTiepKoAnQuan = 0;
            else soLanLienTiepKoAnQuan++;

            if(soLanLienTiepKoAnQuan >= gioi_han_hoa){
                winner = 0;
                return false;
            }

            player = -player;
            luot++;
        }
    }

    static KetQuaSoSanh ChayNhieuVanBot(int soVan,
                                        BotType blueBot,
                                        BotType redBot,
                                        ThongKeO BlueStat[5][5],
                                        ThongKeO RedStat[5][5],
                                        const vector<XepHangO> &BlueTopO,
                                        const vector<XepHangO> &RedTopO,
                                        bool capNhatThongKe){
        KetQuaSoSanh kq;
        BangChungO BlueBangChungTam[5][5] = {};
        BangChungO RedBangChungTam[5][5] = {};
        vector<SuKienGanh> lichSuTam;

        for(int van = 1; van <= soVan; van++){
            banco b;
            int winner = 0;
            long long blueAn = 0, redAn = 0;

            bool win = choiMotVanBot(b,
                                     blueBot,
                                     redBot,
                                     BlueStat,
                                     RedStat,
                                     BlueTopO,
                                     RedTopO,
                                     BlueBangChungTam,
                                     RedBangChungTam,
                                     lichSuTam,
                                     van,
                                     winner,
                                     blueAn,
                                     redAn,
                                     capNhatThongKe);

            kq.blueAnQuan += blueAn;
            kq.redAnQuan += redAn;

            if(!win || winner == 0) kq.hoa++;
            else if(winner == 1) kq.blueWin++;
            else kq.redWin++;
        }

        return kq;
    }

    static void InKetQuaSoSanh(const string &ten,
                               const KetQuaSoSanh &kq,
                               int soVan){
        cout << "\n=====================================================\n";
        cout << ten << '\n';
        cout << "Blue thang: " << kq.blueWin << " (" << fixed << setprecision(2)
             << 100.0 * kq.blueWin / soVan << "%)\n";
        cout << "Red thang : " << kq.redWin << " (" << fixed << setprecision(2)
             << 100.0 * kq.redWin / soVan << "%)\n";
        cout << "Hoa       : " << kq.hoa << " (" << fixed << setprecision(2)
             << 100.0 * kq.hoa / soVan << "%)\n";
        cout << "TB quan Blue an moi van: " << fixed << setprecision(2)
             << 1.0 * kq.blueAnQuan / soVan << '\n';
        cout << "TB quan Red an moi van : " << fixed << setprecision(2)
             << 1.0 * kq.redAnQuan / soVan << '\n';
    }
};

class XuatCSV{
public:
    static string CSVText(const string &s){
        string out = "\"";
        for(char ch : s){
            if(ch == '\"') out += "\"\"";
            else out += ch;
        }
        out += "\"";
        return out;
    }

    static string ToaDo(int r, int c){
        return "(" + to_string(r) + "," + to_string(c) + ")";
    }

    static string DanhSachToaDo(const vector<pair<int, int>> &ds){
        string s = "";
        for(size_t i = 0; i < ds.size(); i++){
            s += ToaDo(ds[i].first, ds[i].second);
            if(i + 1 < ds.size()) s += "; ";
        }
        return s;
    }

    static void GhiBOM(ofstream &f){
        // Giup Excel tren Windows doc file CSV UTF-8 tot hon.
        f << "\xEF\xBB\xBF";
    }

    static void XuatKetQuaTrainCSV(const string &tenFile,
                                   int soVanTrain,
                                   int blueWin,
                                   int redWin,
                                   int hoa,
                                   long long blueAnTong,
                                   long long redAnTong){
        ofstream f(tenFile);
        GhiBOM(f);
        f << fixed << setprecision(2);
        f << "Giai doan,So van,Blue thang,Blue %,Red thang,Red %,Hoa,Hoa %,TB quan Blue an moi van,TB quan Red an moi van\n";
        f << CSVText("Train Random vs Random") << ","
          << soVanTrain << ","
          << blueWin << "," << 100.0 * blueWin / soVanTrain << ","
          << redWin << "," << 100.0 * redWin / soVanTrain << ","
          << hoa << "," << 100.0 * hoa / soVanTrain << ","
          << 1.0 * blueAnTong / soVanTrain << ","
          << 1.0 * redAnTong / soVanTrain << "\n";
        f.close();
    }

    static void XuatTopOCSV(const string &tenFile,
                            const string &tenBen,
                            ThongKeO stat[5][5],
                            int topK = 10){
        ofstream f(tenFile);
        GhiBOM(f);
        f << fixed << setprecision(4);
        f << "Ben,Hang,O,Lan xet,Tong ganh,Tong vay/chet,Diem,TB ganh,TB vay/chet,TB diem\n";

        vector<XepHangO> topO = PhanTichChienLuoc::LayTopO(stat, topK);
        for(size_t i = 0; i < topO.size(); i++){
            int r = topO[i].r;
            int c = topO[i].c;
            double tbGanh = 0.0;
            double tbChet = 0.0;
            double tbDiem = 0.0;

            if(topO[i].lanxet > 0){
                tbGanh = 1.0 * topO[i].tongGanh / topO[i].lanxet;
                tbChet = 1.0 * topO[i].tongChet / topO[i].lanxet;
                tbDiem = 1.0 * topO[i].diem / topO[i].lanxet;
            }

            f << CSVText(tenBen) << ","
              << (i + 1) << ","
              << CSVText(ToaDo(r, c)) << ","
              << topO[i].lanxet << ","
              << topO[i].tongGanh << ","
              << topO[i].tongChet << ","
              << topO[i].diem << ","
              << tbGanh << ","
              << tbChet << ","
              << tbDiem << "\n";
        }
        f.close();
    }

    static void XuatBangChungTopCSV(const string &tenFile,
                                    const string &tenBen,
                                    ThongKeO stat[5][5],
                                    BangChungO bangChung[5][5],
                                    int topK = 5){
        ofstream f(tenFile);
        GhiBOM(f);
        f << fixed << setprecision(2);
        f << "Ben,Loai,Hang/Nhom,O,Diem,So lan vao,Vao va ganh,Quan bi ganh,Ty le ganh (%)\n";

        vector<XepHangO> topO = PhanTichChienLuoc::LayTopO(stat, topK);

        long long vaoTop = 0, ganhTop = 0, quanTop = 0;
        long long vaoNgoaiTop = 0, ganhNgoaiTop = 0, quanNgoaiTop = 0;

        for(size_t i = 0; i < topO.size(); i++){
            int r = topO[i].r;
            int c = topO[i].c;
            long long vao = bangChung[r][c].soLanDiVao;
            long long ganh = bangChung[r][c].soLanGanhSauKhiVao;
            long long quan = bangChung[r][c].tongQuanBiGanh;
            double tyLe = (vao > 0) ? 100.0 * ganh / vao : 0.0;

            f << CSVText(tenBen) << ","
              << CSVText("Chi tiet TOP") << ","
              << (i + 1) << ","
              << CSVText(ToaDo(r, c)) << ","
              << topO[i].diem << ","
              << vao << ","
              << ganh << ","
              << quan << ","
              << tyLe << "\n";
        }

        for(int i = 0; i < 5; i++){
            for(int j = 0; j < 5; j++){
                if(PhanTichChienLuoc::LaOThuocTop(i, j, topO)){
                    vaoTop += bangChung[i][j].soLanDiVao;
                    ganhTop += bangChung[i][j].soLanGanhSauKhiVao;
                    quanTop += bangChung[i][j].tongQuanBiGanh;
                }
                else{
                    vaoNgoaiTop += bangChung[i][j].soLanDiVao;
                    ganhNgoaiTop += bangChung[i][j].soLanGanhSauKhiVao;
                    quanNgoaiTop += bangChung[i][j].tongQuanBiGanh;
                }
            }
        }

        double tyLeTop = (vaoTop > 0) ? 100.0 * ganhTop / vaoTop : 0.0;
        double tyLeNgoaiTop = (vaoNgoaiTop > 0) ? 100.0 * ganhNgoaiTop / vaoNgoaiTop : 0.0;

        f << CSVText(tenBen) << "," << CSVText("So sanh") << ","
          << CSVText("TOP " + to_string(topK)) << ","
          << CSVText("") << ","
          << "" << ","
          << vaoTop << "," << ganhTop << "," << quanTop << "," << tyLeTop << "\n";

        f << CSVText(tenBen) << "," << CSVText("So sanh") << ","
          << CSVText("Ngoai TOP") << ","
          << CSVText("") << ","
          << "" << ","
          << vaoNgoaiTop << "," << ganhNgoaiTop << "," << quanNgoaiTop << "," << tyLeNgoaiTop << "\n";

        f.close();
    }

    static void XuatViDuGanhTopCSV(const string &tenFile,
                                   const string &tenBen,
                                   int player,
                                   ThongKeO stat[5][5],
                                   const vector<SuKienGanh> &lichSuGanh,
                                   int topK = 5,
                                   int soViDuToiDa = 100){
        ofstream f(tenFile);
        GhiBOM(f);
        f << "Ben,Van,Luot,Quan ta truoc khi di,O diem cao sau khi di,Quan dich bi ganh\n";

        vector<XepHangO> topO = PhanTichChienLuoc::LayTopO(stat, topK);
        int dem = 0;

        for(size_t i = 0; i < lichSuGanh.size(); i++){
            const SuKienGanh &sk = lichSuGanh[i];
            if(sk.player != player) continue;
            if(!PhanTichChienLuoc::LaOThuocTop(sk.denR, sk.denC, topO)) continue;

            f << CSVText(tenBen) << ","
              << sk.van << ","
              << sk.luot << ","
              << CSVText(ToaDo(sk.tuR, sk.tuC)) << ","
              << CSVText(ToaDo(sk.denR, sk.denC)) << ","
              << CSVText(DanhSachToaDo(sk.quanDichBiGanh)) << "\n";

            dem++;
            if(dem >= soViDuToiDa) break;
        }
        f.close();
    }

    static void GhiMotDongKetQuaSoSanh(ofstream &f,
                                       const string &ten,
                                       const KetQuaSoSanh &kq,
                                       int soVan){
        f << fixed << setprecision(2);
        f << CSVText(ten) << ","
          << soVan << ","
          << kq.blueWin << "," << 100.0 * kq.blueWin / soVan << ","
          << kq.redWin << "," << 100.0 * kq.redWin / soVan << ","
          << kq.hoa << "," << 100.0 * kq.hoa / soVan << ","
          << 1.0 * kq.blueAnQuan / soVan << ","
          << 1.0 * kq.redAnQuan / soVan << "\n";
    }

    static void XuatKetQuaSoSanhBotCSV(const string &tenFile,
                                       const KetQuaSoSanh &kq1,
                                       const KetQuaSoSanh &kq2,
                                       int soVanTest){
        ofstream f(tenFile);
        GhiBOM(f);
        f << "Giai doan,So van,Blue thang,Blue %,Red thang,Red %,Hoa,Hoa %,TB quan Blue an moi van,TB quan Red an moi van\n";
        GhiMotDongKetQuaSoSanh(f, "BLUE Top-Aware vs RED Random", kq1, soVanTest);
        GhiMotDongKetQuaSoSanh(f, "BLUE Random vs RED Top-Aware", kq2, soVanTest);
        f.close();
    }
};

int main(){
    srand(static_cast<unsigned int>(time(nullptr)));

    // GIAI DOAN 1: Random vs Random de hoc TOP o tiem nang.
    const int soVanTrain = 200;
    ThongKeO BlueStat[5][5] = {};
    ThongKeO RedStat[5][5] = {};
    BangChungO BlueBangChung[5][5] = {};
    BangChungO RedBangChung[5][5] = {};
    vector<SuKienGanh> lichSuGanh;

    int blueWin = 0, redWin = 0, hoa = 0;
    long long blueAnTong = 0, redAnTong = 0;

    vector<XepHangO> topRong;

    for(int van = 1; van <= soVanTrain; van++){
        banco b;
        int winner = 0;
        long long blueAn = 0, redAn = 0;

        bool win = MoPhong::choiMotVanBot(b,
                                          BOT_RANDOM, BOT_RANDOM,
                                          BlueStat, RedStat,
                                          topRong, topRong,
                                          BlueBangChung, RedBangChung,
                                          lichSuGanh,
                                          van,
                                          winner,
                                          blueAn,
                                          redAn,
                                          true);

        blueAnTong += blueAn;
        redAnTong += redAn;

        if(!win || winner == 0) hoa++;
        else if(winner == 1) blueWin++;
        else redWin++;
    }

    vector<XepHangO> BlueTopO = PhanTichChienLuoc::LayTopO(BlueStat, 5);
    vector<XepHangO> RedTopO = PhanTichChienLuoc::LayTopO(RedStat, 5);

    // GIAI DOAN 2: Top-Aware dau voi Random.
    const int soVanTest = 200;

    KetQuaSoSanh kq1 = MoPhong::ChayNhieuVanBot(soVanTest,
                                                BOT_TOP_AWARE, BOT_RANDOM,
                                                BlueStat, RedStat,
                                                BlueTopO, RedTopO,
                                                false);

    KetQuaSoSanh kq2 = MoPhong::ChayNhieuVanBot(soVanTest,
                                                BOT_RANDOM, BOT_TOP_AWARE,
                                                BlueStat, RedStat,
                                                BlueTopO, RedTopO,
                                                false);

    // XUAT FILE CSV: Excel co the mo truc tiep cac file nay.
    XuatCSV::XuatKetQuaTrainCSV("01_ket_qua_train.csv",
                                soVanTrain, blueWin, redWin, hoa,
                                blueAnTong, redAnTong);

    XuatCSV::XuatTopOCSV("02_top_o_blue.csv", "BLUE", BlueStat, 10);
    XuatCSV::XuatTopOCSV("03_top_o_red.csv", "RED", RedStat, 10);

    XuatCSV::XuatBangChungTopCSV("04_bang_chung_blue.csv", "BLUE", BlueStat, BlueBangChung, 5);
    XuatCSV::XuatBangChungTopCSV("05_bang_chung_red.csv", "RED", RedStat, RedBangChung, 5);

    XuatCSV::XuatViDuGanhTopCSV("06_vi_du_ganh_blue.csv", "BLUE", 1, BlueStat, lichSuGanh, 5, 100);
    XuatCSV::XuatViDuGanhTopCSV("07_vi_du_ganh_red.csv", "RED", -1, RedStat, lichSuGanh, 5, 100);

    XuatCSV::XuatKetQuaSoSanhBotCSV("08_ket_qua_so_sanh_bot.csv", kq1, kq2, soVanTest);

    cout << "Da chay xong mo phong va xuat cac file CSV cho Excel.\n";
    cout << "Cac file duoc tao trong cung thu muc voi file .exe:\n";
    cout << "01_ket_qua_train.csv\n";
    cout << "02_top_o_blue.csv\n";
    cout << "03_top_o_red.csv\n";
    cout << "04_bang_chung_blue.csv\n";
    cout << "05_bang_chung_red.csv\n";
    cout << "06_vi_du_ganh_blue.csv\n";
    cout << "07_vi_du_ganh_red.csv\n";
    cout << "08_ket_qua_so_sanh_bot.csv\n";

    return 0;
}
