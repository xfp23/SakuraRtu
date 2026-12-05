#pragma once

#include "app-project.h"

#include <functional>
#include <vector>

class SlintProject
{
public:
    using Step = SakuraProject::Step;
    using StepList = std::vector<Step>;

    struct ProjectData
    {
        slint::SharedString name;
        bool dirty = false;
        int selected = 0;
        StepList steps;
    };

    using ProjectHandler = std::function<void(const ProjectData &)>;

    SlintProject();

    void show();
    void close();

    // Backend -> UI: e.g. apply data loaded by the Import action.
    void SetProjectData(const ProjectData &data);

    // UI -> Backend: read the current editor state at any time.
    ProjectData GetProjectData() const;

    // UI -> Backend: called with the current editor data on Save / Apply.
    void SetSaveHandler(ProjectHandler handler);
    void SetApplyHandler(ProjectHandler handler);

private:
    slint::ComponentHandle<SakuraProject::ProjectWindow> ui_;
    ProjectHandler save_handler_;
    ProjectHandler apply_handler_;

    void BindEvents();
};
