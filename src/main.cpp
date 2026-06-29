#include <bits/stdc++.h>
#include <cmath>
using namespace std;

vector<float> gauss_elim(vector<vector<float>> B)
{
  float D = 0;
  vector<float> V = {0, 0, 0};
  for(int g=0; g<B.size(); g++) {
    for(int i = g+1; i<B.size(); i++) {
      D = B[i][g];
      for(int j=g; j<=B.size(); j++) {
	      B[i][j] = (B[g][j]*D)/B[g][g] - B[i][j];
      }
    }
  }
  V[0]= B[B.size()-1][B.size()]/B[B.size()-1][B.size()-1];
  for(int k=1; k<B.size(); k++) {
    for(int p=1; p<=k; p++) {
      V[k] = V[k]+(B[B.size()-1-k][B.size()-p])*V[p-1];
    }
    V[k] = (B[B.size()-1-k][B.size()]-V[k])/B[B.size()-1-k][B.size()-1-k];
  }
  return V;
}

bool check_result(const vector<vector<float>> &B, const vector<float> &V) {
  for(int i=0; i<B.size(); i++) {
    float sum = 0;
    for(int j=0; j<V.size(); j++) {
      sum += B[i][j]*V[V.size()-j-1];
    }
    if(round(sum) != round(B[i][B.size()])) {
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
  vector<vector<float>> S;
  string line;
  while(getline(input, line)) {
    vector<float> row;
    stringstream ss(line);
    string valueStr;
    while(getline(ss, valueStr, ',')) {
      row.push_back(stof(valueStr));
    }
    S.push_back(row);
  }
  input.close();

  auto U = gauss_elim(S);
  auto passed = check_result(S, U);
  cout << boolalpha;
  cout << "Passed : " << passed << endl;
}
