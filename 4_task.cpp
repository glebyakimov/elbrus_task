#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <cstdint>

struct Request {
    uint64_t adress;  // адрес (большой диапазон)
    uint64_t size;  
};

std::vector<std::vector<size_t>> find_chains(const std::vector<Request>& requests) {

    std::vector<std::vector<size_t>> chains;

    // адрес → список индексов запросов с этим адресом
    std::unordered_map<uint64_t, std::vector<size_t>> by_adress;
    for (size_t i = 0; i < requests.size(); i++) {
        by_adress[requests[i].adress].push_back(i);
    }

    std::unordered_set<uint64_t> end_adress;
    for (const auto& r : requests) {
        end_adress.insert(r.adress + r.size);
    }

    for (size_t i = 0; i < requests.size(); i++) {

        // начало цепочки = адрес не является концом другого запроса
        if (end_adress.find(requests[i].adress) != end_adress.end()) continue;

        std::vector<std::vector<size_t>> stack;
        stack.push_back({i});

        while (!stack.empty()) {

            std::vector<size_t> current = std::move(stack.back());
            stack.pop_back();

            size_t last        = current.back();
            uint64_t next_addr = requests[last].adress + requests[last].size;

            auto it = by_adress.find(next_addr);

            if (it == by_adress.end() || it->second.empty()) {

                chains.push_back(std::move(current));

            } else {

                for (size_t next : it->second) {
                    if (next == last) continue;

                    std::vector<size_t> new_chain = current;
                    new_chain.push_back(next);
                    stack.push_back(std::move(new_chain));
                }
            }
        }
    }

    return chains;
}

void print_chains(const std::vector<std::vector<size_t>>& chains, const std::vector<Request>& requests)
{
    for (const auto& chain : chains) {

        for (size_t i = 0; i < chain.size(); i++) {

            size_t idx = chain[i];
            std::cout << "#" << idx
                      << "[" << requests[idx].adress
                      << "; " << requests[idx].size << "]";

            if (i + 1 < chain.size())
                std::cout << " ";
        }

        std::cout << "\n";
    }
}

int main() {}