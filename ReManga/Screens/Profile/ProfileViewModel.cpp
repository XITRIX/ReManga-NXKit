#include "ProfileViewModel.h"
#include "Cells/ProfileAccountCell/ProfileAccountCell.h"
#include "Cells/ProfileActiveBackendCell/ProfileActiveBackendCell.h"
#include "Cells/ProfileColorPickerCell/ProfileColorPickerCell.h"
#include "Cells/ProfileUserAccountCell/ProfileUserAccountCell.h"
namespace ReManga {
void ProfileViewModel::reload() {
  std::vector<std::shared_ptr<MvvmCollectionSectionModel>> sections;
  auto backend = std::make_shared<MvvmCollectionSectionModel>();
  backend->id = "Backend";
  backend->style = MvvmCollectionSectionModel::Style::insetGrouped;
  backend->items = {std::make_shared<ProfileActiveBackendViewModel>()};
  sections.push_back(backend);
  for (const auto &[key, title, subtitle, icon] : std::vector<
           std::tuple<std::string, std::string, std::string, std::string>>{
           {"remanga", "Re:Manga", "Самый крупный источник манги", "remanga"},
           {"newmanga", "NewManga", "Новый и преспективный источник манги",
            "newmanga"}}) {
    auto account = std::make_shared<ProfileAccountViewModel>();
    account->title.accept(title);
    account->subtitle.accept(subtitle);
    auto image = Image::local(key == "remanga" ? "ReManga" : "NewManga");
    if (key == "remanga")
      image = image.with(NXKit::UIColor::label);
    account->image.accept(image);
    auto user = std::make_shared<ProfileUserAccountViewModel>(services);
    user->title.accept("Залогинься плз");
    user->selectAction =
        [weak = std::weak_ptr<ProfileViewModel>(
             std::static_pointer_cast<ProfileViewModel>(shared_from_this())),
         key] {
          if (auto self = weak.lock(); self && self->showAuthScreen)
            self->showAuthScreen(key);
        };
    auto section = std::make_shared<MvvmCollectionSectionModel>();
    section->id = title;
    section->style = MvvmCollectionSectionModel::Style::insetGrouped;
    section->header = key == "remanga" ? "Аккаунты" : "";
    section->items = {account, user};
    sections.push_back(section);
  }
  auto appearance = std::make_shared<MvvmCollectionSectionModel>();
  appearance->id = "Appearance";
  appearance->header = "Оформление";
  appearance->style = MvvmCollectionSectionModel::Style::insetGrouped;
  appearance->showsSeparators = false;
  appearance->items = {std::make_shared<ProfileColorPickerViewModel>()};
  sections.push_back(appearance);
  items.accept(std::move(sections));
}
void ProfileViewModel::modelSelected(
    const std::shared_ptr<MvvmViewModel> &model) {
  if (auto user = std::dynamic_pointer_cast<ProfileUserAccountViewModel>(model);
      user && user->selectAction)
    user->selectAction();
}
} // namespace ReManga
