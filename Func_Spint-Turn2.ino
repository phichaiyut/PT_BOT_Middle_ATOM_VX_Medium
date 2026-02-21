void sl(int relative_degree) {
  spinDegree(-relative_degree);
}

void sr(int relative_degree) {
  spinDegree(relative_degree);
}

void tl(int relative_degree) {
  turnDegreeFront(-relative_degree);
}

void tr(int relative_degree) {
  turnDegreeFront(relative_degree);
}

void tlb(int relative_degree) {
  turnDegreeBack(-relative_degree);
}

void trb(int relative_degree) {
  turnDegreeBack(relative_degree);
}