#include <unity.h>

#include <microStore/Adapters/UniversalFileSystem.h>

#include "microReticulum.h"

#include <stdlib.h>
#include <unistd.h>

// Path requests are mined before announces. A node that always has one queued
// must still get its announce out. This is a suite of its own because the path
// requests here stay queued until they time out.

class RecordingInterface : public RNS::InterfaceImpl {
public:
	RecordingInterface(const char* name) : RNS::InterfaceImpl(name) { _IN = true; _OUT = true; _online = true; }
	virtual bool send_outgoing(const RNS::Bytes& data) {
		sent.push_back(data);
		InterfaceImpl::handle_outgoing(data);
		return true;
	}
	std::vector<RNS::Bytes> sent;
};

RNS::Reticulum reticulum({RNS::Type::NONE});

void testAnnounceIsMinedDespitePathRequests() {
	// About 65,000 candidates for the announce, and path request stamps that
	// are never found
	RNS::Transport::set_stamp_values(16, 200, 0, 16, 16);

	RecordingInterface* recorder = new RecordingInterface("recorder");
	RNS::Interface interface(recorder);
	RNS::Transport::register_interface(interface);

	reticulum = RNS::Reticulum();
	reticulum.transport_enabled(false);
	reticulum.probe_destination_enabled(false);
	reticulum.start();

	for (int i = 0; i < 3; ++i) RNS::Transport::request_path(RNS::Cryptography::random(16));
	RNS::Destination destination(RNS::Identity(), RNS::Type::Destination::IN, RNS::Type::Destination::SINGLE, "test", "starvation");
	destination.announce();
	TEST_ASSERT_EQUAL_MESSAGE(0, recorder->sent.size(), "nothing sent before mining");

	// Ends before the path requests time out after 15 seconds
	for (int i = 0; i < 48 && recorder->sent.empty(); ++i) RNS::Transport::stamp_tick(200);
	TEST_ASSERT_EQUAL_MESSAGE(1, recorder->sent.size(), "announce sent while path requests are mined");
}

void setUp(void) {}
void tearDown(void) {}

int main(void) {
	// Everything here is written relative to the working directory
	char dir[] = "/tmp/test_stamp_starvation.XXXXXX";
	if (!mkdtemp(dir) || chdir(dir) != 0) return 1;

	microStore::FileSystem filesystem{microStore::Adapters::UniversalFileSystem()};
	filesystem.init();
	RNS::Utilities::OS::register_filesystem(filesystem);

	UNITY_BEGIN();
	RUN_TEST(testAnnounceIsMinedDespitePathRequests);
	return UNITY_END();
}
