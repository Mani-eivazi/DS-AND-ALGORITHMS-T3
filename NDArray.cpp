// نام و نام خانوادگی: مانی عیوضی
// پروژه: پیاده سازی آرایه N بعدی (NDArray)

#include <iostream>
#include <stdexcept>
#include <limits>
using namespace std;

class NDArray
{
private:
    int* dimensions;       // اندازه هر بعد رو نگه می داره
    int* data;             // همه داده های آرایه پشت سر هم اینجا ذخیره میشن
    int dimensionCount;    // تعداد ابعاد آرایه
    size_t totalSize;      // تعداد کل خانه های آرایه

    // اندیس های چندبعدی رو به شماره یک خانه در آرایه data تبدیل می کنه
    size_t calculateOffset(const int indexes[], int count) const
    {
        // باید به تعداد ابعاد، اندیس داشته باشیم
        if (count != dimensionCount)
            throw invalid_argument("Number of indexes is incorrect.");

        if (indexes == nullptr)
            throw invalid_argument("Indexes cannot be null.");

        size_t offset = 0;

        for (int i = 0; i < dimensionCount; i++)
        {
            // چک می کنیم اندیس از محدوده اون بعد بیرون نزده باشه
            if (indexes[i] < 0 || indexes[i] >= dimensions[i])
                throw out_of_range("Index is outside the array.");

            // با این فرمول، اندیس های چندبعدی به یک شماره تبدیل میشن
            // این روش همون ذخیره سازی سطری یا Row-major هست
            offset = offset * dimensions[i] + indexes[i];
        }

        return offset;
    }

public:
    // سازنده: ابعاد رو می گیره و فضای لازم برای داده ها رو می سازه
    NDArray(int count, const int sizes[])
    {
        if (count <= 0)
            throw invalid_argument("Dimension count must be positive.");

        if (sizes == nullptr)
            throw invalid_argument("Dimensions cannot be null.");

        dimensionCount = count;
        totalSize = 1;

        // تعداد کل خانه ها از ضرب اندازه همه ابعاد به دست میاد
        for (int i = 0; i < dimensionCount; i++)
        {
            if (sizes[i] <= 0)
                throw invalid_argument("Every dimension must be positive.");

            // قبل از ضرب، بررسی می کنیم حاصل از ظرفیت size_t بیشتر نشه
            if (totalSize > numeric_limits<size_t>::max() /
                            static_cast<size_t>(sizes[i]))
                throw overflow_error("Array size is too large.");

            totalSize *= static_cast<size_t>(sizes[i]);
        }

        // اندازه هر بعد رو جداگانه ذخیره می کنیم
        dimensions = new int[dimensionCount];

        for (int i = 0; i < dimensionCount; i++)
            dimensions[i] = sizes[i];

        // همه داده ها توی یک آرایه یک بعدی قرار می گیرن
        // پرانتز آخر باعث میشه اول همه خانه ها صفر بشن
        data = new int[totalSize]();
    }

    // سازنده کپی: یک کپی جدا از آرایه اصلی می سازه
    NDArray(const NDArray& other)
    {
        dimensionCount = other.dimensionCount;
        totalSize = other.totalSize;

        dimensions = new int[dimensionCount];
        data = new int[totalSize];

        for (int i = 0; i < dimensionCount; i++)
            dimensions[i] = other.dimensions[i];

        for (size_t i = 0; i < totalSize; i++)
            data[i] = other.data[i];
    }

    // عملگر مساوی: اطلاعات یک آرایه رو داخل آرایه دیگه کپی می کنه
    NDArray& operator=(const NDArray& other)
    {
        // اگر هر دو طرف خود همین شیء باشن، کاری لازم نیست
        if (this == &other)
            return *this;

        int* newDimensions = new int[other.dimensionCount];
        int* newData = nullptr;

        try
        {
            newData = new int[other.totalSize];

            for (int i = 0; i < other.dimensionCount; i++)
                newDimensions[i] = other.dimensions[i];

            for (size_t i = 0; i < other.totalSize; i++)
                newData[i] = other.data[i];
        }
        catch (...)
        {
            // اگر موقع کپی خطایی پیش اومد، حافظه ای که گرفتیم آزاد می کنیم
            delete[] newDimensions;
            delete[] newData;
            throw;
        }

        // حافظه قبلی رو آزاد می کنیم و حافظه جدید رو جایگزین می کنیم
        delete[] dimensions;
        delete[] data;

        dimensions = newDimensions;
        data = newData;
        dimensionCount = other.dimensionCount;
        totalSize = other.totalSize;

        return *this;
    }

    // مخرب: حافظه هایی رو که با new گرفتیم آزاد می کنه
    ~NDArray()
    {
        delete[] dimensions;
        delete[] data;
    }

    // مقدار موردنظر رو در خانه ای که اندیس هاش مشخص شده قرار می ده
    void assign(int value, int count, const int indexes[])
    {
        size_t offset = calculateOffset(indexes, count);
        data[offset] = value;
    }

    // مقدار خانه ای رو که اندیس هاش مشخص شده برمی گردونه
    int read(int count, const int indexes[]) const
    {
        size_t offset = calculateOffset(indexes, count);
        return data[offset];
    }

    // تعداد ابعاد آرایه رو برمی گردونه
    int getDimensionCount() const
    {
        return dimensionCount;
    }

    // تعداد کل خانه های آرایه رو برمی گردونه
    size_t getTotalSize() const
    {
        return totalSize;
    }
};

int main()
{
    try
    {
        // اینجا یک آرایه سه بعدی با اندازه های 2 و 3 و 4 می سازیم
        int sizes[] = {2, 3, 4};
        NDArray arr(3, sizes);

        // اندیس چند خانه ای که می خوایم باهاشون کار کنیم
        int index1[] = {0, 0, 0};
        int index2[] = {1, 2, 3};
        int index3[] = {1, 0, 2};

        // مقدار دادن به خانه های انتخاب شده
        arr.assign(10, 3, index1);
        arr.assign(50, 3, index2);
        arr.assign(25, 3, index3);

        // خوندن مقدار همون خانه ها و چاپ نتیجه
        cout << "Value at [0][0][0]: "
             << arr.read(3, index1) << endl;

        cout << "Value at [1][2][3]: "
             << arr.read(3, index2) << endl;

        cout << "Value at [1][0][2]: "
             << arr.read(3, index3) << endl;
    }
    catch (const exception& error)
    {
        // اگر یکی از بررسی ها خطا بده، پیامش اینجا چاپ میشه
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
