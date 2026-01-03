#include "byte_stream.hh"
#include "debug.hh"

using namespace std;

ByteStream::ByteStream( uint64_t capacity )
  : capacity_(capacity),
    error_(false),
    buffer_(),
    bytes_written_(0),
    bytes_read_(0),
    input_ended_(false)
{}
// Push data to stream, but only as much as available capacity allows.
void Writer::push( string data )
{
  if(this->input_ended_ == true){
    return;
  }

  const uint64_t available =
      this->capacity_ - this->buffer_.size();

  const uint64_t to_write =
      std::min<uint64_t>(available, data.size());

  for (uint64_t i = 0; i < to_write; ++i) {
    this->buffer_.push_back((data[i]));
  }

  this->bytes_written_ += to_write;
}

// Signal that the stream has reached its ending. Nothing more will be written.
void Writer::close()
{
  this->input_ended_ = true;
}

// Has the stream been closed?
bool Writer::is_closed() const
{
  return this->input_ended_ == true; // Your code here.
}

// How many bytes can be pushed to the stream right now?
uint64_t Writer::available_capacity() const
{

  return this->capacity_ - this->buffer_.size(); // Your code here.
}

// Total number of bytes cumulatively pushed to the stream
uint64_t Writer::bytes_pushed() const
{
  return this->bytes_written_; // Your code here.
}

// Peek at the next bytes in the buffer -- ideally as many as possible.
// It's not required to return a string_view of the *whole* buffer, but
// if the peeked string_view is only one byte at a time, it will probably force
// the caller to do a lot of extra work.
string_view Reader::peek() const
{
  if ( this->buffer_.empty() ) {
    return {};  // 空的 string_view，表示没有数据
  }

  // 只“看”第一个字节
  return string_view( &this->buffer_.front(), 1 );
}

// Remove `len` bytes from the buffer.
void Reader::pop( uint64_t len )
{
   
  const uint64_t to_read =
      std::min<uint64_t>(len, this->buffer_.size());
  for (uint64_t i = 0; i < to_read; ++i) {
    this->buffer_.pop_front();
  }
  this->bytes_read_ += to_read;
}

bool Reader::is_finished() const
{
  return this->input_ended_ && this->buffer_.empty();
}

uint64_t Reader::bytes_buffered() const
{
  return this->buffer_.size();
}

uint64_t Reader::bytes_popped() const
{
  return this->bytes_read_;
}