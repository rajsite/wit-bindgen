#include <test_cpp.h>

using exports::test::list_variant::to_test::Entry;
using exports::test::list_variant::to_test::Item;

namespace {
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

wit::vector<Entry> build_entries() {
  auto entries = wit::vector<Entry>::allocate(3);
  entries.initialize(0, Entry{wit::string::from_view("alpha"), num_item(42)});
  entries.initialize(1, Entry{wit::string::from_view("beta"), text_item("hello world")});
  entries.initialize(2, Entry{wit::string::from_view("gamma"), toggle_item(true)});
  return entries;
}
} // namespace

wit::vector<Entry> exports::test::list_variant::to_test::MakeEntries() {
  return build_entries();
}

wit::vector<Entry>
exports::test::list_variant::to_test::Roundtrip(wit::vector<Entry> items) {
  // Echo the owned list straight back; the result is lowered again, exercising
  // the exported non-canonical list result path a second time.
  return items;
}
