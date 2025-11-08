
#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/datetime.h>
#include <wx/calctrl.h>
#include <wx/timectrl.h>
#include <wx/menu.h>
#include <vector>
#include <algorithm>

// Comment structure
struct Comment {
    wxString text;
    wxDateTime timestamp;
    
    Comment(const wxString& txt) : text(txt), timestamp(wxDateTime::Now()) {}
};

// Task structure
struct Task {
    wxString description;
    wxDateTime dateTime;
    wxString status;
    std::vector<Comment> comments;
    
    Task(const wxString& desc, const wxDateTime& dt, const wxString& stat = "Not Started") 
        : description(desc), dateTime(dt), status(stat) {}
};

// Date/Time picker dialog
class DateTimeDialog : public wxDialog {
public:
    DateTimeDialog(wxWindow* parent);
    wxDateTime GetDateTime() const;
    
private:
    wxCalendarCtrl* calendar;
    wxTimePickerCtrl* timePicker;
    void OnOK(wxCommandEvent& event);
    wxDECLARE_EVENT_TABLE();
};

wxBEGIN_EVENT_TABLE(DateTimeDialog, wxDialog)
    EVT_BUTTON(wxID_OK, DateTimeDialog::OnOK)
wxEND_EVENT_TABLE()

DateTimeDialog::DateTimeDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, "Select Date and Time", 
               wxDefaultPosition, wxSize(400, 450)) {
    
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    
    wxStaticText* title = new wxStaticText(this, wxID_ANY, "Choose Date and Time");
    wxFont titleFont = title->GetFont();
    titleFont.SetPointSize(12);
    titleFont.SetWeight(wxFONTWEIGHT_BOLD);
    title->SetFont(titleFont);
    mainSizer->Add(title, 0, wxALL | wxALIGN_CENTER_HORIZONTAL, 10);
    
    calendar = new wxCalendarCtrl(this, wxID_ANY, wxDefaultDateTime,
                                  wxDefaultPosition, wxDefaultSize,
                                  wxCAL_SHOW_HOLIDAYS | wxCAL_MONDAY_FIRST);
    mainSizer->Add(calendar, 1, wxALL | wxEXPAND, 10);
    
    wxBoxSizer* timeSizer = new wxBoxSizer(wxHORIZONTAL);
    wxStaticText* timeLabel = new wxStaticText(this, wxID_ANY, "Time:");
    timeSizer->Add(timeLabel, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
    
    timePicker = new wxTimePickerCtrl(this, wxID_ANY);
    timeSizer->Add(timePicker, 1);
    
    mainSizer->Add(timeSizer, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);
    
    wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    buttonSizer->AddStretchSpacer();
    
    wxButton* okButton = new wxButton(this, wxID_OK, "OK");
    wxButton* cancelButton = new wxButton(this, wxID_CANCEL, "Cancel");
    
    okButton->SetDefault();
    
    buttonSizer->Add(okButton, 0, wxRIGHT, 5);
    buttonSizer->Add(cancelButton);
    buttonSizer->AddStretchSpacer();
    
    mainSizer->Add(buttonSizer, 0, wxEXPAND | wxALL, 10);
    
    SetSizer(mainSizer);
    Centre();
}

void DateTimeDialog::OnOK(wxCommandEvent& event) {
    EndModal(wxID_OK);
}

wxDateTime DateTimeDialog::GetDateTime() const {
    wxDateTime selectedDate = calendar->GetDate();
    wxDateTime selectedTime = timePicker->GetValue();
    
    wxDateTime result = selectedDate;
    result.SetHour(selectedTime.GetHour());
    result.SetMinute(selectedTime.GetMinute());
    result.SetSecond(0);
    
    return result;
}

// Comments dialog
class CommentsDialog : public wxDialog {
public:
    CommentsDialog(wxWindow* parent, const std::vector<Comment>& comments);
};

CommentsDialog::CommentsDialog(wxWindow* parent, const std::vector<Comment>& comments)
    : wxDialog(parent, wxID_ANY, "Task Comments", 
               wxDefaultPosition, wxSize(500, 400)) {
    
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    
    wxStaticText* title = new wxStaticText(this, wxID_ANY, "Comments");
    wxFont titleFont = title->GetFont();
    titleFont.SetPointSize(11);
    titleFont.SetWeight(wxFONTWEIGHT_BOLD);
    title->SetFont(titleFont);
    mainSizer->Add(title, 0, wxALL | wxALIGN_CENTER_HORIZONTAL, 10);
    
    wxTextCtrl* commentsText = new wxTextCtrl(this, wxID_ANY, "",
                                              wxDefaultPosition, wxDefaultSize,
                                              wxTE_MULTILINE | wxTE_READONLY | wxTE_WORDWRAP);
    
    if (comments.empty()) {
        commentsText->SetValue("No comments yet.");
    } else {
        wxString allComments;
        for (const auto& comment : comments) {
            allComments += "[" + comment.timestamp.Format("%Y-%m-%d %I:%M %p") + "]\n";
            allComments += comment.text + "\n\n";
        }
        commentsText->SetValue(allComments);
    }
    
    mainSizer->Add(commentsText, 1, wxEXPAND | wxALL, 10);
    
    wxButton* closeButton = new wxButton(this, wxID_OK, "Close");
    mainSizer->Add(closeButton, 0, wxALIGN_CENTER_HORIZONTAL | wxALL, 10);
    
    SetSizer(mainSizer);
    Centre();
}

// Main application
class TodoApp : public wxApp {
public:
    virtual bool OnInit();
};

// Main frame
class TodoFrame : public wxFrame {
public:
    TodoFrame();
    
private:
    wxPanel* mainPanel;
    wxButton* selectDateTimeButton;
    wxTextCtrl* taskInput;
    wxButton* addButton;
    wxListCtrl* taskList;
    
    std::vector<Task> tasks;
    wxDateTime selectedDateTime;
    long selectedTaskIndex;
    
    void OnSelectDateTime(wxCommandEvent& event);
    void OnAddTask(wxCommandEvent& event);
    void OnTaskLeftClick(wxListEvent& event);
    void OnTaskDoubleClick(wxListEvent& event);
    void OnAddComment(wxCommandEvent& event);
    void OnViewComments(wxCommandEvent& event);
    void OnChangeStatus(wxCommandEvent& event);
    void OnDeleteTask(wxCommandEvent& event);
    void OnEditTask(wxCommandEvent& event);
    void RefreshTaskList();
    wxString GetStatusIcon(const wxString& status);
    wxColour GetStatusColour(const wxString& status);
    
    enum {
        ID_SELECT_DATETIME = wxID_HIGHEST + 1,
        ID_ADD_COMMENT,
        ID_VIEW_COMMENTS,
        ID_STATUS_NOT_STARTED,
        ID_STATUS_IN_PROGRESS,
        ID_STATUS_COMPLETE,
        ID_DELETE_TASK,
        ID_EDIT_TASK
    };
    
    wxDECLARE_EVENT_TABLE();
};

wxBEGIN_EVENT_TABLE(TodoFrame, wxFrame)
    EVT_BUTTON(ID_SELECT_DATETIME, TodoFrame::OnSelectDateTime)
    EVT_BUTTON(wxID_ADD, TodoFrame::OnAddTask)
    EVT_LIST_ITEM_SELECTED(wxID_ANY, TodoFrame::OnTaskLeftClick)
    EVT_LIST_ITEM_ACTIVATED(wxID_ANY, TodoFrame::OnTaskDoubleClick)
    EVT_MENU(ID_ADD_COMMENT, TodoFrame::OnAddComment)
    EVT_MENU(ID_VIEW_COMMENTS, TodoFrame::OnViewComments)
    EVT_MENU(ID_STATUS_NOT_STARTED, TodoFrame::OnChangeStatus)
    EVT_MENU(ID_STATUS_IN_PROGRESS, TodoFrame::OnChangeStatus)
    EVT_MENU(ID_STATUS_COMPLETE, TodoFrame::OnChangeStatus)
    EVT_MENU(ID_DELETE_TASK, TodoFrame::OnDeleteTask)
    EVT_MENU(ID_EDIT_TASK, TodoFrame::OnEditTask)
wxEND_EVENT_TABLE()

wxIMPLEMENT_APP(TodoApp);

bool TodoApp::OnInit() {
    TodoFrame* frame = new TodoFrame();
    frame->Show(true);
    return true;
}

TodoFrame::TodoFrame() 
    : wxFrame(nullptr, wxID_ANY, "To-Do List", wxDefaultPosition, wxSize(900, 600)),
      selectedTaskIndex(-1) {
    
    selectedDateTime = wxDateTime::Now();
    
    mainPanel = new wxPanel(this);
    mainPanel->SetBackgroundColour(wxColour(242, 209, 182));
    
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    
    mainSizer->AddSpacer(20);
    
    wxPanel* inputPanel = new wxPanel(mainPanel);
    inputPanel->SetBackgroundColour(wxColour(242, 209, 182));
    wxBoxSizer* inputSizer = new wxBoxSizer(wxHORIZONTAL);
    
    wxPanel* textContainer = new wxPanel(inputPanel);
    textContainer->SetBackgroundColour(*wxWHITE);
    wxBoxSizer* textSizer = new wxBoxSizer(wxVERTICAL);
    
    taskInput = new wxTextCtrl(textContainer, wxID_ANY, "", 
                               wxDefaultPosition, wxSize(-1, 80), 
                               wxTE_MULTILINE | wxBORDER_SIMPLE);
    taskInput->SetHint("Enter task description...");
    taskInput->SetBackgroundColour(*wxWHITE);
    
    textSizer->Add(taskInput, 1, wxEXPAND | wxALL, 5);
    textContainer->SetSizer(textSizer);
    
    inputSizer->Add(textContainer, 1, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
    
    wxBoxSizer* buttonSizer = new wxBoxSizer(wxVERTICAL);
    
    selectDateTimeButton = new wxButton(inputPanel, ID_SELECT_DATETIME, 
                                       "Select Date/Time", 
                                       wxDefaultPosition, wxSize(130, 35));
    selectDateTimeButton->SetBackgroundColour(wxColour(100, 150, 200));
    selectDateTimeButton->SetForegroundColour(*wxWHITE);
    wxFont btnFont = selectDateTimeButton->GetFont();
    btnFont.SetWeight(wxFONTWEIGHT_BOLD);
    selectDateTimeButton->SetFont(btnFont);
    buttonSizer->Add(selectDateTimeButton, 0, wxBOTTOM, 5);
    
    addButton = new wxButton(inputPanel, wxID_ADD, "Add Task", 
                            wxDefaultPosition, wxSize(130, 35));
    addButton->SetBackgroundColour(wxColour(100, 180, 100));
    addButton->SetForegroundColour(*wxWHITE);
    wxFont buttonFont = addButton->GetFont();
    buttonFont.SetWeight(wxFONTWEIGHT_BOLD);
    addButton->SetFont(buttonFont);
    buttonSizer->Add(addButton, 0);
    
    inputSizer->Add(buttonSizer, 0, wxALIGN_CENTER_VERTICAL);
    
    inputPanel->SetSizer(inputSizer);
    mainSizer->Add(inputPanel, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);
    
    mainSizer->AddSpacer(20);
    
    wxStaticText* instructions = new wxStaticText(mainPanel, wxID_ANY, 
        "Click on a task to see options");
    instructions->SetForegroundColour(wxColour(80, 80, 80));
    mainSizer->Add(instructions, 0, wxALIGN_CENTER_HORIZONTAL | wxBOTTOM, 10);
    
    taskList = new wxListCtrl(mainPanel, wxID_ANY, 
                             wxDefaultPosition, wxDefaultSize,
                             wxLC_REPORT | wxLC_SINGLE_SEL);
    
    taskList->SetBackgroundColour(*wxWHITE);
    
    taskList->InsertColumn(0, "Status", wxLIST_FORMAT_LEFT, 130);
    taskList->InsertColumn(1, "Date & Time", wxLIST_FORMAT_LEFT, 180);
    taskList->InsertColumn(2, "Task", wxLIST_FORMAT_LEFT, 500);
    
    mainSizer->Add(taskList, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 20);
    
    mainPanel->SetSizer(mainSizer);
    
    SetMinSize(wxSize(800, 500));
    Centre();
}

void TodoFrame::OnSelectDateTime(wxCommandEvent& event) {
    DateTimeDialog dialog(this);
    
    if (dialog.ShowModal() == wxID_OK) {
        selectedDateTime = dialog.GetDateTime();
    }
}

wxString TodoFrame::GetStatusIcon(const wxString& status) {
    if (status == "Complete") return "[X]";
    if (status == "In Progress") return "[~]";
    return "[ ]";
}

wxColour TodoFrame::GetStatusColour(const wxString& status) {
    if (status == "Complete") return wxColour(40, 160, 40);
    if (status == "In Progress") return wxColour(220, 150, 20);
    return wxColour(100, 100, 100);
}

void TodoFrame::OnAddTask(wxCommandEvent& event) {
    wxString description = taskInput->GetValue().Trim();
    
    if (description.IsEmpty()) {
        wxMessageBox("Please enter a task description!", "Empty Task", 
                    wxOK | wxICON_WARNING, this);
        return;
    }
    
    tasks.push_back(Task(description, selectedDateTime, "Not Started"));
    
    std::sort(tasks.begin(), tasks.end(), 
        [](const Task& a, const Task& b) {
            return a.dateTime < b.dateTime;
        });
    
    taskInput->Clear();
    taskInput->SetFocus();
    
    RefreshTaskList();
}

void TodoFrame::RefreshTaskList() {
    taskList->DeleteAllItems();
    
    for (size_t i = 0; i < tasks.size(); i++) {
        const Task& task = tasks[i];
        
        wxString statusText = GetStatusIcon(task.status) + " " + task.status;
        long index = taskList->InsertItem(i, statusText);
        
        wxString dateTimeStr = task.dateTime.Format("%b %d, %Y  %I:%M %p");
        taskList->SetItem(index, 1, dateTimeStr);
        
        taskList->SetItem(index, 2, task.description);
        
        taskList->SetItemTextColour(index, GetStatusColour(task.status));
        
        if (task.status == "In Progress") {
            wxFont font = taskList->GetItemFont(index);
            font.MakeBold();
            taskList->SetItemFont(index, font);
        }
        
        if (task.status == "Complete") {
            wxFont font = taskList->GetItemFont(index);
            font.MakeStrikethrough();
            taskList->SetItemFont(index, font);
        }
    }
}

void TodoFrame::OnTaskLeftClick(wxListEvent& event) {
    selectedTaskIndex = event.GetIndex();
    
    if (selectedTaskIndex < 0 || selectedTaskIndex >= (long)tasks.size()) {
        return;
    }
    
    wxMenu menu;
    menu.Append(ID_ADD_COMMENT, "Add Comment");
    menu.Append(ID_VIEW_COMMENTS, "View Comments");
    menu.AppendSeparator();
    menu.Append(ID_EDIT_TASK, "Edit Task Description");
    menu.AppendSeparator();
    
    wxMenu* statusMenu = new wxMenu();
    statusMenu->AppendRadioItem(ID_STATUS_NOT_STARTED, "Not Started");
    statusMenu->AppendRadioItem(ID_STATUS_IN_PROGRESS, "In Progress");
    statusMenu->AppendRadioItem(ID_STATUS_COMPLETE, "Complete");
    
    const wxString& currentStatus = tasks[selectedTaskIndex].status;
    if (currentStatus == "Not Started") {
        statusMenu->Check(ID_STATUS_NOT_STARTED, true);
    } else if (currentStatus == "In Progress") {
        statusMenu->Check(ID_STATUS_IN_PROGRESS, true);
    } else if (currentStatus == "Complete") {
        statusMenu->Check(ID_STATUS_COMPLETE, true);
    }
    
    menu.AppendSubMenu(statusMenu, "Change Status");
    menu.AppendSeparator();
    menu.Append(ID_DELETE_TASK, "Delete Task");
    
    PopupMenu(&menu);
}

void TodoFrame::OnAddComment(wxCommandEvent& event) {
    if (selectedTaskIndex < 0 || selectedTaskIndex >= (long)tasks.size()) {
        return;
    }
    
    wxTextEntryDialog dialog(this, 
                            "Enter comment:", 
                            "Add Comment");
    
    if (dialog.ShowModal() == wxID_OK) {
        wxString commentText = dialog.GetValue().Trim();
        if (!commentText.IsEmpty()) {
            tasks[selectedTaskIndex].comments.push_back(Comment(commentText));
            wxMessageBox("Comment added!", "Success", wxOK | wxICON_INFORMATION, this);
        }
    }
}

void TodoFrame::OnViewComments(wxCommandEvent& event) {
    if (selectedTaskIndex < 0 || selectedTaskIndex >= (long)tasks.size()) {
        return;
    }
    
    CommentsDialog dialog(this, tasks[selectedTaskIndex].comments);
    dialog.ShowModal();
}

void TodoFrame::OnTaskDoubleClick(wxListEvent& event) {
    selectedTaskIndex = event.GetIndex();
    
    if (selectedTaskIndex < 0 || selectedTaskIndex >= (long)tasks.size()) {
        return;
    }
    
    Task& task = tasks[selectedTaskIndex];
    
    wxTextEntryDialog dialog(this, 
                            "Edit task description:", 
                            "Edit Task",
                            task.description);
    
    if (dialog.ShowModal() == wxID_OK) {
        wxString newDescription = dialog.GetValue().Trim();
        if (!newDescription.IsEmpty()) {
            task.description = newDescription;
            RefreshTaskList();
        }
    }
}

void TodoFrame::OnChangeStatus(wxCommandEvent& event) {
    if (selectedTaskIndex < 0 || selectedTaskIndex >= (long)tasks.size()) {
        return;
    }
    
    Task& task = tasks[selectedTaskIndex];
    
    switch (event.GetId()) {
        case ID_STATUS_NOT_STARTED:
            task.status = "Not Started";
            break;
        case ID_STATUS_IN_PROGRESS:
            task.status = "In Progress";
            break;
        case ID_STATUS_COMPLETE:
            task.status = "Complete";
            break;
    }
    
    RefreshTaskList();
}

void TodoFrame::OnDeleteTask(wxCommandEvent& event) {
    if (selectedTaskIndex < 0 || selectedTaskIndex >= (long)tasks.size()) {
        return;
    }
    
    wxString taskDesc = tasks[selectedTaskIndex].description;
    
    int result = wxMessageBox(
        "Delete task: \"" + taskDesc + "\"?",
        "Confirm Delete",
        wxYES_NO | wxICON_QUESTION,
        this
    );
    
    if (result == wxYES) {
        tasks.erase(tasks.begin() + selectedTaskIndex);
        RefreshTaskList();
    }
}

void TodoFrame::OnEditTask(wxCommandEvent& event) {
    if (selectedTaskIndex < 0 || selectedTaskIndex >= (long)tasks.size()) {
        return;
    }
    
    Task& task = tasks[selectedTaskIndex];
    
    wxTextEntryDialog dialog(this, 
                            "Edit task description:", 
                            "Edit Task",
                            task.description);
    
    if (dialog.ShowModal() == wxID_OK) {
        wxString newDescription = dialog.GetValue().Trim();
        if (!newDescription.IsEmpty()) {
            task.description = newDescription;
            RefreshTaskList();
        }
    }
}