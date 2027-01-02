// sequence_window.cpp -- whether a number lies in the range of a window
namespace Quazal {

// A number with a destructor. The name is invented.
class WindowNumber {
public:
    ~WindowNumber() {}

    unsigned int GetValue() const { return m_value; }

private:
    unsigned int m_value;
};

// A range of numbers. Nobody in the program asks for it. The names are invented.
class NumberWindow {
public:
    virtual ~NumberWindow();                                                            // slot 0
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual void unk_slot_4();
    virtual WindowNumber GetFirst() = 0;                                                // slot 5
    virtual WindowNumber GetLast() = 0;                                                 // slot 6

    bool Contains(unsigned int number);                                                 // 0x4bd790
};

// NumberWindow::Contains -- whether the number lies between both ends. The name is invented.
bool NumberWindow::Contains(unsigned int number)
{
    return number >= GetFirst().GetValue() && number <= GetLast().GetValue();
}

} // namespace Quazal
