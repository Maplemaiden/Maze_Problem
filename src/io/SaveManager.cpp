#include "io/SaveManager.h"

#include "core/Cell.h"
#include "core/Code.h"
#include "core/Piece.h"
#include "core/Player.h"

#include <fstream>
#include <sstream>

namespace mizhen {

namespace {

std::string modeToString(GameMode mode) {
    switch (mode) {
        case GameMode::Solo: return "solo";
        case GameMode::PvP:  return "pvp";
        case GameMode::PvE:  return "pve";
    }
    return "solo";
}
GameMode modeFromString(const std::string& s) {
    if (s == "pvp") return GameMode::PvP;
    if (s == "pve") return GameMode::PvE;
    return GameMode::Solo;
}

TurnPhase phaseFromString(const std::string& s) {
    if (s == "BlankSliding") return TurnPhase::BlankSliding;
    return TurnPhase::SelectDirection;
}

std::string phaseToString(TurnPhase phase) {
    return phase == TurnPhase::BlankSliding ? "BlankSliding" : "SelectDirection";
}

}  // namespace

GameSnapshot SaveManager::toSnapshot(const Game& game) {
    GameSnapshot snap;
    snap.config = game.config();
    snap.score1 = game.scores().score(Camp::Player1);
    snap.score2 = game.scores().score(Camp::Player2);
    snap.roundIndex = game.turn().roundIndex();
    snap.currentCamp = game.turn().currentCamp();
    snap.phase = game.phase();
    snap.p1Skips = game.player(Camp::Player1).consecutiveSkips();
    snap.p2Skips = game.player(Camp::Player2).consecutiveSkips();
    snap.status = game.status();
    snap.endReason = game.endInfo().reason;
    snap.winner = game.endInfo().winner;
    snap.isDraw = game.endInfo().isDraw;
    snap.player1Name = game.player(Camp::Player1).name();
    snap.player2Name = game.player(Camp::Player2).name();

    const int size = game.board().size();
    snap.cells.assign(size, std::vector<CellData>(size));
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            const Cell& cell = game.board().at(r, c);
            CellData data;
            data.type = cell.type();
            data.letter = cell.code().letter();
            data.digit = cell.code().digit();
            data.pieceId = cell.pieceId();
            snap.cells[r][c] = data;
        }
    }

    for (const Player* pl : game.allPlayers()) {
        for (const Piece& piece : pl->pieces()) {
            snap.pieces.push_back(
                {piece.id(), piece.camp(), piece.code().letter(), piece.code().digit(),
                 piece.row(), piece.col()});
            if (piece.id() >= snap.nextPieceId) snap.nextPieceId = piece.id() + 1;
        }
    }
    return snap;
}

bool SaveManager::save(const Game& game, const std::string& path) {
    const GameSnapshot snap = toSnapshot(game);
    std::ofstream out(path);
    if (!out.is_open()) return false;

    out << "[meta]\n";
    out << "version=1\n";
    out << "mode=" << modeToString(snap.config.mode) << '\n';
    out << "board_size=" << snap.config.boardSize << '\n';
    out << "round=" << snap.roundIndex << '\n';
    out << "current_player=" << (snap.currentCamp == Camp::Player1 ? 1 : 2) << '\n';
    out << "phase=" << phaseToString(snap.phase) << '\n';
    out << "max_rounds=" << snap.config.maxRounds << '\n';
    out << "seed=" << snap.config.seed << '\n';
    out << "use_fixed_seed=" << (snap.config.useFixedSeed ? 1 : 0) << '\n';
    out << "next_piece_id=" << snap.nextPieceId << '\n';
    out << "status=" << (snap.status == GameStatus::Playing ? "playing" : "finished") << '\n';
    out << "player1_name=" << snap.player1Name << '\n';
    out << "player2_name=" << snap.player2Name << '\n';
    out << "p1_skips=" << snap.p1Skips << '\n';
    out << "p2_skips=" << snap.p2Skips << '\n';
    out << "ai_difficulty="
        << (snap.config.aiDifficulty == AIDifficulty::Easy ? "easy" : "normal") << '\n';

    out << "\n[scores]\n";
    out << "p1=" << snap.score1 << '\n';
    out << "p2=" << snap.score2 << '\n';

    out << "\n[board]\n";
    for (int r = 0; r < snap.config.boardSize; ++r) {
        for (int c = 0; c < snap.config.boardSize; ++c) {
            const CellData& cell = snap.cells[r][c];
            out << r << ',' << c << ',';
            if (cell.type == CellType::Empty) {
                out << "EMPTY\n";
            } else if (cell.type == CellType::NeutralCode) {
                out << "NEUTRAL," << cell.letter << ',' << cell.digit << '\n';
            } else {
                const char* camp = (cell.pieceId % 2 == 0) ? "P2" : "P1";
                (void)camp;
                out << "PIECE," << cell.pieceId << ',' << cell.letter << ','
                    << cell.digit << '\n';
            }
        }
    }

    out << "\n[pieces]\n";
    for (const PieceData& piece : snap.pieces) {
        const char* camp = piece.camp == Camp::Player1 ? "P1" : "P2";
        out << piece.id << ',' << camp << ',' << piece.row << ',' << piece.col << ','
            << piece.letter << ',' << piece.digit << '\n';
    }
    return true;
}

bool SaveManager::load(const std::string& path, Game& game) {
    std::ifstream in(path);
    if (!in.is_open()) return false;

    GameSnapshot snap;
    std::string section;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        if (line[0] == '[') {
            section = line;
            continue;
        }

        if (section == "[meta]") {
            const auto pos = line.find('=');
            if (pos == std::string::npos) continue;
            const std::string key = line.substr(0, pos);
            const std::string val = line.substr(pos + 1);
            if (key == "mode") snap.config.mode = modeFromString(val);
            else if (key == "board_size") {
                snap.config.boardSize = std::stoi(val);
                snap.cells.assign(snap.config.boardSize,
                                  std::vector<CellData>(snap.config.boardSize));
            }
            else if (key == "round") snap.roundIndex = std::stoi(val);
            else if (key == "current_player")
                snap.currentCamp = (val == "1") ? Camp::Player1 : Camp::Player2;
            else if (key == "phase") snap.phase = phaseFromString(val);
            else if (key == "max_rounds") snap.config.maxRounds = std::stoi(val);
            else if (key == "seed") snap.config.seed = static_cast<unsigned>(std::stoul(val));
            else if (key == "use_fixed_seed") snap.config.useFixedSeed = (val == "1");
            else if (key == "next_piece_id") snap.nextPieceId = std::stoi(val);
            else if (key == "status")
                snap.status = (val == "playing") ? GameStatus::Playing : GameStatus::Finished;
            else if (key == "player1_name") snap.player1Name = val;
            else if (key == "player2_name") snap.player2Name = val;
            else if (key == "p1_skips") snap.p1Skips = std::stoi(val);
            else if (key == "p2_skips") snap.p2Skips = std::stoi(val);
            else if (key == "ai_difficulty") {
                snap.config.aiDifficulty =
                    (val == "easy") ? AIDifficulty::Easy : AIDifficulty::Normal;
            }
        } else if (section == "[scores]") {
            const auto pos = line.find('=');
            if (pos == std::string::npos) continue;
            const std::string key = line.substr(0, pos);
            const std::string val = line.substr(pos + 1);
            if (key == "p1") snap.score1 = std::stoi(val);
            else if (key == "p2") snap.score2 = std::stoi(val);
        } else if (section == "[board]") {
            if (snap.cells.empty() && snap.config.boardSize > 0) {
                snap.cells.assign(snap.config.boardSize,
                                  std::vector<CellData>(snap.config.boardSize));
            }
            std::istringstream iss(line);
            std::string token;
            std::vector<std::string> tokens;
            while (std::getline(iss, token, ',')) tokens.push_back(token);
            if (tokens.size() < 3) continue;
            const int r = std::stoi(tokens[0]);
            const int c = std::stoi(tokens[1]);
            if (r < 0 || c < 0 || r >= snap.config.boardSize || c >= snap.config.boardSize) {
                continue;
            }
            CellData data;
            if (tokens[2] == "EMPTY") {
                data.type = CellType::Empty;
            } else if (tokens[2] == "NEUTRAL" && tokens.size() >= 5) {
                data.type = CellType::NeutralCode;
                data.letter = tokens[3][0];
                data.digit = std::stoi(tokens[4]);
            } else if (tokens[2] == "PIECE" && tokens.size() >= 6) {
                data.type = CellType::Piece;
                data.pieceId = std::stoi(tokens[3]);
                data.letter = tokens[4][0];
                data.digit = std::stoi(tokens[5]);
            }
            snap.cells[r][c] = data;
        } else if (section == "[pieces]") {
            std::istringstream iss(line);
            std::string token;
            std::vector<std::string> tokens;
            while (std::getline(iss, token, ',')) tokens.push_back(token);
            if (tokens.size() < 6) continue;
            PieceData piece;
            piece.id = std::stoi(tokens[0]);
            piece.camp = (tokens[1] == "P1") ? Camp::Player1 : Camp::Player2;
            piece.row = std::stoi(tokens[2]);
            piece.col = std::stoi(tokens[3]);
            piece.letter = tokens[4][0];
            piece.digit = std::stoi(tokens[5]);
            snap.pieces.push_back(piece);
        }
    }

    return game.restoreFromSnapshot(snap);
}

}  // namespace mizhen
