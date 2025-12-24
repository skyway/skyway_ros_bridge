# Memberを識別するID
string id

# Memberの名前
string name

# Memberのメタデータ
string metadata

# Memberがローカルかリモートかを示す値 ("local", "remote")
string side

# MemberがPublishしているPublication一覧
Publication[] publications

# MemberがSubscribeしているSubscription一覧
Subscription[] subscriptions
