#include "ProfileDetailsViewModel.h"
#include "Cells/ProfileDetailsButtonCell/ProfileDetailsButtonViewModel.h"

namespace ReManga {
ProfileDetailsViewModel::ProfileDetailsViewModel(std::shared_ptr<Services> service)
    : services(std::move(service)) {
  title.accept("Re:Manga");
}

void ProfileDetailsViewModel::binding() {
  auto weak = std::weak_ptr<ProfileDetailsViewModel>(
      std::static_pointer_cast<ProfileDetailsViewModel>(shared_from_this()));
  auto bookmarks = std::make_shared<ProfileDetailsButtonViewModel>();
  bookmarks->title.accept("Закладки");
  bookmarks->image = NXKit::UIImage::systemImageNamed("bookmark.circle.fill");
  bookmarks->disclosure = true;
  bookmarks->selectAction = [weak] {
    if (auto self = weak.lock(); self && self->showBookmarks)
      self->showBookmarks();
  };

  auto signOut = std::make_shared<ProfileDetailsButtonViewModel>();
  signOut->title.accept("Выйти из профиля");
  signOut->style = ProfileDetailsButtonViewModel::Style::destructive;
  signOut->selectAction = [weak] {
    if (auto self = weak.lock())
      self->deauth();
  };

  auto bookmarkSection = std::make_shared<MvvmCollectionSectionModel>();
  bookmarkSection->id = "Bookmarks";
  bookmarkSection->style = MvvmCollectionSectionModel::Style::insetGrouped;
  bookmarkSection->items = {bookmarks};
  auto logoutSection = std::make_shared<MvvmCollectionSectionModel>();
  logoutSection->id = "Exit";
  logoutSection->style = MvvmCollectionSectionModel::Style::insetGrouped;
  logoutSection->items = {signOut};
  items.accept({bookmarkSection, logoutSection});
}
void ProfileDetailsViewModel::deauth() {
  if (services->signOut()) {
    if (dismissProfile)
      dismissProfile();
    return;
  }
  auto weak = std::weak_ptr<ProfileDetailsViewModel>(
      std::static_pointer_cast<ProfileDetailsViewModel>(shared_from_this()));
  state.accept({ViewModelState::Kind::error, "Не удалось удалить сохранённый сеанс", [weak] {
    if (auto self = weak.lock())
      self->deauth();
  }});
}
void ProfileDetailsViewModel::itemSelected(const std::shared_ptr<MvvmViewModel> &model) {
  if (auto button = std::dynamic_pointer_cast<ProfileDetailsButtonViewModel>(model);
      button && button->selectAction)
    button->selectAction();
}
} // namespace ReManga
