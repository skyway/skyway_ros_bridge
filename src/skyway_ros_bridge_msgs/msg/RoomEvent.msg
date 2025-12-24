# 発生したイベント種別
# ("metadata_updated", "member_joined", "member_left", "member_metadata_updated", "stream_published", "stream_unpublished", "publication_metadata_updated", "publication_subscribed", "publication_unsubscribed")
string type

# イベント受信時刻 (UnixTimestamp, ナノ秒)
int64 timestamp

# イベントに関連するMemberのID
string member_id

# イベントに関連するPublicationのID
string publication_id

# イベントに関連するPublicationのタイプ ("video", "audio", "data")
string publication_type

# イベントに関連するSubscriptionのID
string subscription_id

# イベントに関係するリソースのメタデータ
string metadata
