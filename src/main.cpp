#include <bits/stdc++.h>
#include <cmath>
#include <torch/torch.h>
using namespace std;

torch::Tensor gauss_elim(const torch::Tensor& B)
{
  float D = 0;
  torch::Tensor V = torch::zeros({B.size(0)});
  for(int g=0; g<B.size(0); g++) {
    for(int i = g+1; i<B.size(0); i++) {
      D = B[i][g].item<float>();
      for(int j=g; j<=B.size(0); j++) {
	      B[i][j] = (B[g][j].item<float>() * D) / B[g][g].item<float>() - B[i][j].item<float>();
      }
    }
  }
  V[0] = B[B.size(0)-1][B.size(0)].item<float>() / B[B.size(0)-1][B.size(0)-1].item<float>();
  for(int k=1; k<B.size(0); k++) {
    for(int p=1; p<=k; p++) {
      V[k] = V[k].item<float>() + (B[B.size(0)-1-k][B.size(0)-p].item<float>()) * V[p-1].item<float>();
    }
    V[k] = (B[B.size(0)-1-k][B.size(0)].item<float>() - V[k].item<float>()) / B[B.size(0)-1-k][B.size(0)-1-k].item<float>();
  }
  return V;
}

bool check_result(const torch::Tensor& B, const torch::Tensor& V) {
  for(int i=0; i<B.size(0); i++) {
    float sum = 0;
    for(int j=0; j<V.size(0); j++) {
      sum += B[i][j].item<float>() * V[V.size(0)-j-1].item<float>();
    }
    if(round(sum) != round(B[i][B.size(0)].item<float>())) {
      return false;
    }
  }
  return true;
}

int main() {
  // e.g., a text file where each line contains comma-separated coefficients for one equation
  // 10,31,-34,18  represents the equation: 10y1 + 31y2 - 34y3 = 18
  ifstream input("path/to/input/txt");
  if (!input.is_open()) {
    cout << "Could not open the file!" << endl;
    return 1;
  }

  string textLine;
  int rows = 0;
  int cols = 0;
  while(getline(input, textLine)) {
    if(textLine.empty()) {
      continue;
    }
    rows++;
    if(rows == 1) {
        stringstream ss(textLine);
        string valueStr;
        while(getline(ss, valueStr, ',')) {
            cols++;
        }
    }
  }

  input.clear();
  input.seekg(0);

  torch::Tensor S = torch::empty({rows, cols});
  string line;
  int i = 0;
  while(getline(input, line) && i<S.size(0)) {
    if(line.empty()) {
      continue;
    }
    stringstream ss(line);
    string valueStr;
    int j = 0;
    while(getline(ss, valueStr, ',') && j<S.size(1)) {
      S.index_put_({i, j}, stof(valueStr));
      j++;
    }
    i++;
  }
  input.close();

  auto U = gauss_elim(S);
  auto passed = check_result(S, U);
  cout << boolalpha;
  cout << "Passed : " << passed << endl;
}
