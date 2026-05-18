#pragma once

using GLubyte = unsigned char;

namespace pangolin {

class OpenGlMatrix {
 public:
  OpenGlMatrix() {
    SetIdentity();
  }

  void SetIdentity() {
    for (int i = 0; i < 16; ++i) {
      m[i] = 0.0;
    }
    m[0] = 1.0;
    m[5] = 1.0;
    m[10] = 1.0;
    m[15] = 1.0;
  }

  double m[16];
};

}  // namespace pangolin
