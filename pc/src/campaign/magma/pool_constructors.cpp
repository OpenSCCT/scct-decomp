// pool_constructors.cpp -- the constructors of the pools the objects of a package come from
#include "actions.h"
#include "areas.h"
#include "children.h"
#include "contents.h"
#include "edit_box.h"
#include "handlers.h"
#include "instances.h"
#include "keyframes.h"
#include "list_content.h"
#include "materials.h"
#include "slider_content.h"
#include "text.h"

namespace magma {

// BlockPool<T>::BlockPool starts a pool without blocks and switched off. The program keeps one copy
// for each class of objects. The position beside the code of a class tells whose copy it is.
template BlockPool<Cursor>::BlockPool();
template BlockPool<Image>::BlockPool();
template BlockPool<GotoFrameAction>::BlockPool();
template BlockPool<ContinueAction>::BlockPool();
template BlockPool<StopAction>::BlockPool();
template BlockPool<PushPageAction>::BlockPool();
template BlockPool<PopPageAction>::BlockPool();
template BlockPool<Material>::BlockPool();
template BlockPool<AreaInst>::BlockPool();
template BlockPool<Text>::BlockPool();
template BlockPool<Slider>::BlockPool();
template BlockPool<ButtonArea>::BlockPool();
template BlockPool<RectKeyframe>::BlockPool();
template BlockPool<PositionKeyframe>::BlockPool();
template BlockPool<TextKeyframe>::BlockPool();
template BlockPool<ButtonInst>::BlockPool();
template BlockPool<AutonomousAreaInst>::BlockPool();
template BlockPool<ImageKeyframe>::BlockPool();
template BlockPool<RectShapeKeyframe>::BlockPool();
template BlockPool<ActionVector>::BlockPool();
template BlockPool<CheckButton>::BlockPool();
template BlockPool<CheckBoxArea>::BlockPool();
template BlockPool<CheckBoxInst>::BlockPool();
template BlockPool<RadioButton>::BlockPool();
template BlockPool<Placeholder>::BlockPool();
template BlockPool<RectShape>::BlockPool();
template BlockPool<TimedKeyVector>::BlockPool();

} // namespace magma
