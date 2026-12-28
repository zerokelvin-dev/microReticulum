/*
 * Copyright (c) 2023 Chad Attermann
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at:
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 */

#pragma once

#include "../Bytes.h"

#include <stdint.h>
#include <memory>

namespace RNS { namespace Cryptography {

	const Bytes sha256(const Bytes& data);
	const Bytes sha512(const Bytes& data);

	// SHA-256 of a fixed prefix followed by a varying suffix. The prefix is
	// hashed once, so each digest() only costs the blocks after it.
	class SHA256Prefix {
	public:
		explicit SHA256Prefix(const Bytes& prefix);
		~SHA256Prefix();
		void digest(const uint8_t* suffix, size_t size, uint8_t hash[32]);
	private:
		struct State;
		std::unique_ptr<State> _state;
	};

} }
