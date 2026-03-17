#include <print>
#include <functional>
#include <unordered_map>
#include <vector>
#include <thread>
#include <chrono>
#include <random>
#include <sys/ioctl.h>

using array = std::vector<uint>;

std::string ALGO{};
ushort WL{}, WH{};
size_t ARRSIZE{25};
uint GAP{1}, TIME{100};
uint DMIN{1}, DMAX{25};
char SYM{'|'};

void sleepfor(uint ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

int initTermSize() {
    winsize ws{};
    int retcode = ioctl(0, TIOCGWINSZ, &ws);
    WL = ws.ws_col;
    WH = ws.ws_row;
    return retcode;
}

void draw(array& arr) {
    std::print("\033[2J\033[{};0H", WH - 1);
    for (size_t i = 0; i < ARRSIZE; i++) {
        for (size_t j = 0; j < arr[i]; j++) {
            std::print("{}\033[1D\033[1A", SYM);
        }
        std::print("\033[{};{}H", WH - 1, (i + 1) * (GAP + 1) + 1);
    }
    std::println("");
}

void genArray(array& arr) {
    std::random_device dev;
    std::mt19937 gen(dev());
    std::uniform_int_distribution<uint> dist{DMIN, DMAX};
    for (int i = 0; i < ARRSIZE; i++)
        arr.push_back(dist(gen));
}

void bubble_sort(array& arr) {
    for (int i = 0; i < ARRSIZE; i++) {
        for (int j = 0; j < ARRSIZE - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                uint temp{arr[j]};
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                sleepfor(TIME);
                draw(arr);
            }
        }
    }
}

void insertion_sort(array& arr) {
    for (int i = 1; i < ARRSIZE; i++) {
        int j = i;
        while (j > 0 && arr[j - 1] > arr[j]) {
            uint temp{arr[j]};
            arr[j] = arr[j - 1];
            arr[--j] = temp;
            sleepfor(TIME);
            draw(arr);
        }
    }
}

const std::unordered_map<std::string, std::function<void(array&)>> func_map {
    {"bubble", bubble_sort},
    {"insert", insertion_sort}
};

void printUse(char* cmd) {
    std::println("usage:\n\t{} [-h] [-s size] [-S symbol] [-d min:max] [-t ms] [-g gap] [algorithm]", cmd);
    exit(1);
}

void printHelp(char* cmd) {
    std::println("usage:\n\
\t{} [-h] [-s size] [-S symbol] [-d min:max] [-t ms] [-g gap] [algorithm]\n\
algorithms:\n\
\tbubble sort: bubble\n\
\tinsertion sort: insert\n", cmd);
    exit(0);
}

void processInput(int argc, char** argv) {
    std::string op{};
    if (std::string(argv[argc - 1]) == "-h") printHelp(argv[0]);
    if (argc < 2) printUse(argv[0]);
    for (int i = 1; i < argc - 2; i++) {
        op = argv[i];
        if (op == "-h") {
            printHelp(argv[0]);
        } else if (op == "-s") {
            ARRSIZE = std::stoi(argv[++i]);
        } else if (op == "-S") {
            SYM = argv[++i][0];
        } else if (op == "-d") {
            std::string d{argv[++i]};
            int di = d.find(':');
            if (di == d.npos || di == d.size() - 1) printUse(argv[0]);
            DMIN = std::stoi(d.substr(0, di));
            DMAX = std::stoi(d.substr(di + 1));
            if (DMIN > DMAX) printUse(argv[0]);
        } else if (op == "-t") {
            TIME = std::stoi(argv[++i]);
        } else if (op == "-g") {
            GAP = std::stoi(argv[++i]);
        } else printUse(argv[0]);
    }
    ALGO = std::string(argv[argc - 1]);
    if (!func_map.contains(ALGO)) printUse(argv[0]);
}

int main(int argc, char** argv) {
    initTermSize();
    processInput(argc, argv);
    array arr{};
    genArray(arr);
    draw(arr);
    std::print(" ");
    func_map.at(ALGO)(arr);
    std::println("");
    return 0;
}