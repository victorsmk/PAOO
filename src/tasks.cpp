#include <l1/tasks.hpp>

namespace paoo
{
    namespace tasks
    {

        BufferTask::BufferTask(const std::string &name, std::size_t size, int fill)
            : data_(name, size, fill), result_(0)
        {
        }

        void BufferTask::run()
        {
            long accumulator = 0;
            for (std::size_t i = 0; i < data_.size(); ++i)
                accumulator = combine(accumulator, data_.at(i)); // virtual call
            result_ = accumulator;
        }

        std::string BufferTask::describe() const { return kind() + " over '" + data_.name() + "'"; }
        long BufferTask::result() const { return result_; }

        long SumTask::combine(long accumulator, int value) const { return accumulator + value; }
        std::string SumTask::kind() const { return "Sum"; }

        long SquareSumTask::combine(long accumulator, int value) const
        {
            return accumulator + static_cast<long>(value) * value;
        }
        std::string SquareSumTask::kind() const { return "Sum of squares"; }

    } // namespace tasks
} // namespace paoo