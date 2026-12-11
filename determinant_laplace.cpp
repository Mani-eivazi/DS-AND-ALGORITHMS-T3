#include <iostream>
#include <vector>
using namespace std;

// محاسبه دترمینان با روش بسط لاپلاس
long long determinant(vector<vector<long long>> matrix)
{
    int n = matrix.size();

    // شرط توقف برای ماتریس یک در یک
    if (n == 1)
        return matrix[0][0];

    // شرط توقف برای ماتریس دو در دو
    if (n == 2)
        return matrix[0][0] * matrix[1][1]
             - matrix[0][1] * matrix[1][0];

    long long result = 0;

    // بسط نسبت به سطر اول
    for (int col = 0; col < n; col++)
    {
        vector<vector<long long>> smaller;

        // ساخت ماتریس کوچک‌تر با حذف سطر اول و ستون انتخاب‌شده
        for (int i = 1; i < n; i++)
        {
            vector<long long> row;

            for (int j = 0; j < n; j++)
            {
                if (j != col)
                    row.push_back(matrix[i][j]);
            }

            smaller.push_back(row);
        }

        // محاسبه دترمینان ماتریس کوچک‌تر
        long long subDet = determinant(smaller);

        // اعمال علامت مثبت و منفی به صورت یکی در میان
        if (col % 2 == 0)
            result += matrix[0][col] * subDet;
        else
            result -= matrix[0][col] * subDet;
    }

    return result;
}

int main()
{
    int n;

    cout << "Enter matrix size: ";
    cin >> n;

    if (cin.fail() || n <= 0)
    {
        cout << "Invalid size!" << endl;
        return 1;
    }

    vector<vector<long long>> matrix(n, vector<long long>(n));

    cout << "Enter matrix elements:" << endl;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (!(cin >> matrix[i][j]))
            {
                cout << "Invalid matrix element!" << endl;
                return 1;
            }
        }
    }

    cout << "Determinant = " << determinant(matrix) << endl;

    return 0;
}
