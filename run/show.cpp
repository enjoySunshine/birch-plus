#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/stream.h"
#include <cstdio>
#include <cstring>
#include <string>
std::string dump(rapidjson::Document& d) {
  if (d.HasParseError() || !d.IsNumber()) return "ERR";
  rapidjson::StringBuffer buf;
  rapidjson::Writer<rapidjson::StringBuffer> w(buf);
  d.Accept(w);
  return buf.GetString();
}
void one(const char* name, const char* in) {
  rapidjson::Document a;
  a.Parse(in);
  rapidjson::StringStream ss(in);
  rapidjson::Document b;
  b.ParseStream(ss);
  auto A = dump(a);
  auto B = dump(b);
  std::printf("%s whole=%s byte=%s same=%d\n", name, A.c_str(), B.c_str(), A==B);
}
int main() {
  one("plus", "+12");
  one("one", "1");
  one("dot", "1.0");
  one("half", "1.5");
  one("zero", "00.1");
  one("plushalf", "+1.5");
  one("plus2", "+2.0");
  one("two", "2.0");
  one("neg", "-1");
  one("neg0", "-0.0");
  return 0;
}
