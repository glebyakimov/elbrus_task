#include <iostream>
#include <vector>
#include <algorithm>
#include <string>


template<typename T>
T weight_matter(const std::vector<T> &elems, const std::vector<double> &weights, double x){

    //будем это реализовывать через префиксные суммы
    std::vector<double> prefix(weights.size() + 1, 0.0);

    for (size_t i = 0; i < weights.size(); i++) {
        prefix[i + 1] = prefix[i] + weights[i];
    }

    double new_x = x * prefix.back(); // грубо говоря "отнормировали"

    //с помощью upper_bound ишем нужный отрезок
    auto it = upper_bound(prefix.begin(), prefix.end(), new_x);
    int ind = std::max(0, std::min((int)(it - prefix.begin() - 1), (int)elems.size() - 1));

    return elems[ind];
}

int main(){

    std::vector<std::string> elems = {"тойота", "лада", "бмв", "порш 911 турбо с"};
    std::vector<double>    weights = {5, 1, 7, 15};

    std::vector<double> test_x = {0, 0.05, 0.2, 0.3, 0.5, 0.85, 0.99, 1};

    for(int i = 0; i < test_x.size(); i++) {
        std::cout << weight_matter(elems, weights, test_x[i]) << std::endl;
    }
}
