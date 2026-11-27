#pragma once
#include "BaseViewModel.h"
#include "Screens/Overlays/Error/ErrorViewController.h"
#include "Screens/Overlays/Loading/LoadingViewController.h"
#include <UIKit.h>
namespace ReManga {
template <class VM> class BaseViewController : public NXKit::UIViewController {
public:
  explicit BaseViewController(std::shared_ptr<VM> model)
      : viewModel(std::move(model)) {}
  std::shared_ptr<VM> viewModel;
  DisposeBag disposeBag;
  void viewDidLoad() override {
    NXKit::UIViewController::viewDidLoad();
    view()->setBackgroundColor(NXKit::UIColor::systemBackground);
    disposeBag.push_back(viewModel->state.bind(
        [weak = this->template weak_from_base<BaseViewController<VM>>()](
            const ViewModelState &state) {
          if (auto self = weak.lock())
            self->stateDidChange(state);
        }));
  }
  void viewDidLayoutSubviews() override {
    NXKit::UIViewController::viewDidLayoutSubviews();
    if (overlayViewController)
      overlayViewController->view()->setFrame(view()->bounds());
  }
  virtual void attachOverlayViewController(
      const std::shared_ptr<NXKit::UIViewController> &controller) {
    addChild(controller);
    controller->view()->setFrame(view()->bounds());
    view()->addSubview(controller->view());
    controller->didMoveToParent(this->shared_from_this());
  }
  virtual void stateDidChange(const ViewModelState &state) {
    if (overlayViewController) {
      overlayViewController->willMoveToParent(nullptr);
      overlayViewController->view()->removeFromSuperview();
      overlayViewController->removeFromParent();
      overlayViewController = nullptr;
    }
    if (state.kind == ViewModelState::Kind::loading) {
      overlayViewController = NXKit::new_shared<LoadingViewController>();
      attachOverlayViewController(overlayViewController);
    }
    if (state.kind == ViewModelState::Kind::error) {
      overlayViewController = NXKit::new_shared<ErrorViewController>(
          std::make_shared<ErrorViewModel>(state));
      attachOverlayViewController(overlayViewController);
    }
  }

protected:
  std::shared_ptr<NXKit::UIViewController> overlayViewController;
};
} // namespace ReManga
