#include <UnitTest++/UnitTest++.h>
#include "datareader.h"
#include "datawriter.h"
#include <fstream>
#include <cstdio>
#include <cstdint>

#define FILE_NAME "test_data.bin"

SUITE(FileTests) {

struct EmptyFile {
    EmptyFile() { std::ofstream f(FILE_NAME); }
    ~EmptyFile() { std::remove(FILE_NAME); }
};

struct ZeroVectors {
    ZeroVectors() {
        std::ofstream f(FILE_NAME, std::ios::binary);
        uint32_t n = 0;
        f.write(reinterpret_cast<const char*>(&n), sizeof n);
    }
    ~ZeroVectors() { std::remove(FILE_NAME); }
};

struct EmptyVectors {
    BinaryData data{{}, {}};
    EmptyVectors() {
        std::ofstream f(FILE_NAME, std::ios::binary);
        uint32_t n = static_cast<uint32_t>(data.size());
        f.write(reinterpret_cast<const char*>(&n), sizeof n);
        for (auto& v : data) {
            uint32_t s = static_cast<uint32_t>(v.size());
            f.write(reinterpret_cast<const char*>(&s), sizeof s);
        }
    }
    ~EmptyVectors() { std::remove(FILE_NAME); }
};

struct DataVectors {
    BinaryData data{{1.0f, 2.0f, 3.0f}, {-1.2f, -3.3f}, {2.234e12f}};
    DataVectors() {
        std::ofstream f(FILE_NAME, std::ios::binary);
        uint32_t n = static_cast<uint32_t>(data.size());
        f.write(reinterpret_cast<const char*>(&n), sizeof n);
        for (auto& v : data) {
            uint32_t s = static_cast<uint32_t>(v.size());
            f.write(reinterpret_cast<const char*>(&s), sizeof s);
            if (s > 0)
                f.write(reinterpret_cast<const char*>(v.data()), s * sizeof(float));
        }
    }
    ~DataVectors() { std::remove(FILE_NAME); }
};

struct BrokenStructure {
    BinaryData data{{1.0f, 2.0f}};
    BrokenStructure() {
        std::ofstream f(FILE_NAME, std::ios::binary);
        uint32_t n = static_cast<uint32_t>(data.size()) + 1;  // N завышен
        f.write(reinterpret_cast<const char*>(&n), sizeof n);
        for (auto& v : data) {
            uint32_t s = static_cast<uint32_t>(v.size());
            f.write(reinterpret_cast<const char*>(&s), sizeof s);
            f.write(reinterpret_cast<const char*>(v.data()), s * sizeof(float));
        }
    }
    ~BrokenStructure() { std::remove(FILE_NAME); }
};

TEST(NoFileTest) {
    DataReader r("notfound.bin");
    CHECK_THROW(r.read(), std::ios_base::failure);
}

TEST_FIXTURE(EmptyFile, EmptyFileTest) {
    DataReader r(FILE_NAME);
    CHECK_THROW(r.read(), std::ios_base::failure);
}

TEST_FIXTURE(ZeroVectors, ZeroVectorsTest) {
    DataReader r(FILE_NAME);
    auto data = r.read();
    CHECK_EQUAL(0u, data.size());
}

TEST_FIXTURE(EmptyVectors, EmptyVectorsTest) {
    DataReader r(FILE_NAME);
    auto data = r.read();
    CHECK_EQUAL(2u, data.size());
    CHECK_EQUAL(0u, data[0].size());
    CHECK_EQUAL(0u, data[1].size());
}

TEST_FIXTURE(DataVectors, DataVectorsTest) {
    DataReader r(FILE_NAME);
    auto readed = r.read();
    CHECK(data.size() == readed.size());
    for (size_t i = 0; i < data.size(); ++i) {
        CHECK(data[i].size() == readed[i].size());
        for (size_t j = 0; j < data[i].size(); ++j)
            CHECK_CLOSE(data[i][j], readed[i][j], 1e-6f);
    }
}

TEST_FIXTURE(BrokenStructure, BrokenStructureTest) {
    DataReader r(FILE_NAME);
    CHECK_THROW(r.read(), std::ios_base::failure);
}

TEST(DataWriterTest) {
    std::vector<float> data{6.0f, -4.5f, 2.234e12f};
    {
        DataWriter w(FILE_NAME);
        w.write(data);
    }

    std::ifstream f(FILE_NAME, std::ios::binary);
    CHECK(f.is_open());
    uint32_t count = 0;
    f.read(reinterpret_cast<char*>(&count), sizeof count);
    CHECK_EQUAL(3u, count);
    float vals[3] = {};
    f.read(reinterpret_cast<char*>(vals), sizeof vals);
    CHECK_CLOSE(6.0f, vals[0], 1e-6f);
    CHECK_CLOSE(-4.5f, vals[1], 1e-6f);
    CHECK_CLOSE(2.234e12f, vals[2], 1e6f);
    std::remove(FILE_NAME);
}

TEST(DataWriterNoFileTest) {
    std::vector<float> data{1.0f};
    DataWriter w("/nonexistent_dir/out.bin");
    CHECK_THROW(w.write(data), std::ios_base::failure);
}

}
