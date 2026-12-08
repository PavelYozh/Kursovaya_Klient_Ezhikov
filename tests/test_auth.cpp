#include <UnitTest++/UnitTest++.h>
#include "authenticator.h"
#include <fstream>
#include <cstdio>
#include <string>

#define AUTH_FILE "test_auth.conf"

SUITE(AuthTests) {

struct AuthFixture {
    AuthFixture() {
        std::ofstream f(AUTH_FILE);
        f << "user:SupErP@$$w0rd\n";
    }
    ~AuthFixture() { std::remove(AUTH_FILE); }
};

TEST_FIXTURE(AuthFixture, LoadCredentialsTest) {
    Authenticator auth(AUTH_FILE);
    auth.loadCredentials();
    CHECK_EQUAL(std::string("user"), auth.getLogin());
}

TEST(NoAuthFileTest) {
    Authenticator auth("notfound.conf");
    CHECK_THROW(auth.loadCredentials(), std::ios_base::failure);
}

TEST_FIXTURE(AuthFixture, SaltUniquenessTest) {
    Authenticator auth(AUTH_FILE);
    auth.loadCredentials();
    std::string salt1 = auth.generateSalt();
    std::string salt2 = auth.generateSalt();
    CHECK(salt1 != salt2);
}

TEST_FIXTURE(AuthFixture, SaltLengthTest) {
    Authenticator auth(AUTH_FILE);
    auth.loadCredentials();
    std::string salt = auth.generateSalt();
    CHECK_EQUAL(16u, salt.size());
}

TEST_FIXTURE(AuthFixture, SaltAlphabetTest) {
    Authenticator auth(AUTH_FILE);
    auth.loadCredentials();
    for (int i = 0; i < 100; ++i) {
        std::string salt = auth.generateSalt();
        CHECK_EQUAL(16u, salt.size());
        for (char c : salt) {
            bool digit  = (c >= '0' && c <= '9');
            bool letter = (c >= 'A' && c <= 'F');
            CHECK(digit || letter);
        }
    }
}

TEST_FIXTURE(AuthFixture, EtalonHashTest) {
    // соль 4F9C429F5C6884DB726445BE,
    // пароль SupErP@$$w0rd, SHA256(salt||password) =
    // 9C67ABCFAD8E46E78F89173497800E5EE143D67C28765A60C947221E7114FF68
    Authenticator auth(AUTH_FILE);
    auth.loadCredentials();
    std::string hash = auth.computeHash("4F9C429F5C6884DB726445BE");
    CHECK_EQUAL(
        std::string("9C67ABCFAD8E46E78F89173497800E5EE143D67C28765A60C947221E7114FF68"),
        hash);
}

TEST_FIXTURE(AuthFixture, FormMessageLengthTest) {
    Authenticator auth(AUTH_FILE);
    auth.loadCredentials();
    std::string msg = auth.formMessage();
    // LOGIN(4) + SALT16(16) + HASH(64) = 84
    CHECK_EQUAL(84u, msg.size());
    CHECK_EQUAL(std::string("user"), msg.substr(0, 4));
}

TEST(NoCredentialsTest) {
    Authenticator auth(AUTH_FILE);
    CHECK_THROW(auth.formMessage(), std::logic_error);
}

}
