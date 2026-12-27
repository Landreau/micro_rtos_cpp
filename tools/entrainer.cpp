#include <mlpack.hpp>
#include <iostream>

int main() {
    arma::mat data;
    if (!data.load("temperatures.csv", arma::csv_ascii)) return 1;
    data = data.t();

    arma::mat X = data.row(0);
    arma::Row<size_t> y = arma::conv_to<arma::Row<size_t>>::from(data.row(1));

    // 800 mesures pour apprendre, 200 pour tester
    arma::mat Xtrain = X.cols(0, 799), Xtest = X.cols(800, 999);
    arma::Row<size_t> ytrain = y.cols(0, 799), ytest = y.cols(800, 999);

    mlpack::DecisionTree<> arbre(Xtrain, ytrain, 2);   // 2 catégories

    arma::Row<size_t> pred;
    arbre.Classify(Xtest, pred);

    size_t detectees = arma::accu((pred == 1) % (ytest == 1));
    size_t anomalies = arma::accu(ytest == 1);
    size_t alertes = arma::accu(pred == 1);

    std::cout << "Rappel : " << detectees << " / " << anomalies << std::endl;
    std::cout << "Precision : " << detectees << " / " << alertes << std::endl;

    mlpack::Save("arbre.bin", arbre, mlpack::Fatal);
}
