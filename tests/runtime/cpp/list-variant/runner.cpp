#include <assert.h>
#include <runner_cpp.h>

using ::test::list_variant::to_test::Entry;
using ::test::list_variant::to_test::Item;

namespace {
// Validate a list against the fixed reference data produced by both
// `make-entries` and `roundtrip`. Checks variant discriminants and payloads,
// which is exactly what an in-place (aliased) lowering would corrupt.
void check_expected(wit::vector<Entry> const &got) {
  assert(got.size() == 3);

  assert(got[0].key.get_view() == "alpha");
  assert(got[0].value.variants.index() == 0);
  assert(std::get<Item::Num>(got[0].value.variants).value == 42);

  assert(got[1].key.get_view() == "beta");
  assert(got[1].value.variants.index() == 1);
  assert(std::get<Item::Text>(got[1].value.variants).value.get_view() ==
         "hello world");

  assert(got[2].key.get_view() == "gamma");
  assert(got[2].value.variants.index() == 2);
  assert(std::get<Item::Toggle>(got[2].value.variants).value == true);
}

Item num_item(uint32_t n) {
  Item it;
  it.variants = Item::Num{n};
  return it;
}
Item text_item(const char *s) {
  Item it;
  it.variants = Item::Text{wit::string::from_view(s)};
  return it;
}
Item toggle_item(bool b) {
  Item it;
  it.variants = Item::Toggle{b};
  return it;
}
} // namespace

void exports::runner::Run() {
  using namespace ::test::list_variant::to_test;

  // (1) Exported non-canonical list result: the callee builds and returns it.
  {
    auto entries = MakeEntries();
    check_expected(entries);
  }

  // (2) Imported (borrowed) non-canonical list argument, plus an exported list
  //     result on the way back. Build a list here, pass a borrowed view to
  //     `roundtrip`, and verify both the echoed result and the still-borrowed
  //     original are intact (the lowering must neither corrupt nor free the
  //     caller-owned element contents).
  {
    auto sent = wit::vector<Entry>::allocate(3);
    sent.initialize(0, Entry{wit::string::from_view("alpha"), num_item(42)});
    sent.initialize(1, Entry{wit::string::from_view("beta"), text_item("hello world")});
    sent.initialize(2, Entry{wit::string::from_view("gamma"), toggle_item(true)});

    auto got = Roundtrip(sent.get_const_view());
    check_expected(got);
    check_expected(sent);
  }
}
